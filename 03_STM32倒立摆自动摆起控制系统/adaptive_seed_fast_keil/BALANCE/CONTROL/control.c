/***********************************************
Brand: WHEELTEC
Website: wheeltec.net
Taobao shop: shop114407458.taobao.com
Aliexpress: https://minibalance.aliexpress.com/store/4455017
Version:1.0
Update: 2021-12-09

All rights reserved
***********************************************/
#include "control.h"
#include <math.h>
int Balance_Pwm, Position_Pwm;
u8 Position_Target;
u8 Swing_up = 1;

float Bias;
float Last_Bias, D_Bias;
int balance;

float Position_PWM, Last_Position, Position_Bias, Position_Differential;
float Position_Least;

u8 auto_run = 1;
u8 autorun_step0 = 1;
u8 autorun_step1 = 0;
u8 autorun_step2 = 0;
long Target_Position;
float D_Angle_Balance;
long success_count = 0;
u8 success_flag = 0;
long wait_count = 0;
long D_Count;
float Last_Angle_Balance;

u8 left, right;
static u8 boundary_recover_state = 0;
static u16 boundary_center_count = 0;
static u8 swingup_reset_request = 0;
static u8 bangbang_reset_request = 0;
static u8 sine_reset_request = 0;
static u8 adaptive_reset_request = 0;
static long swingup_center = POSITION_MIDDLE;
static u8 balance_only_mode = 0;

static int clamp_int(int value, int min_value, int max_value)
{
	if (value > max_value)
		return max_value;
	if (value < min_value)
		return min_value;
	return value;
}

static int slew_int(int target, int *last, int max_step)
{
	int delta;

	delta = target - *last;
	if (delta > max_step)
		target = *last + max_step;
	else if (delta < -max_step)
		target = *last - max_step;

	*last = target;
	return target;
}

static int Track_Wall_Limit(int moto)
{
	int wall_pwm;

	if (Encoder > (POSITION_LIMIT_MAX - POSITION_LIMIT_MARGIN))
	{
		wall_pwm = 1800 + (Encoder - (POSITION_LIMIT_MAX - POSITION_LIMIT_MARGIN)) * 3;
		wall_pwm = clamp_int(wall_pwm, 1800, 6200);
		if (moto < wall_pwm)
			moto = wall_pwm;
	}
	else if (Encoder < (POSITION_LIMIT_MIN + POSITION_LIMIT_MARGIN))
	{
		wall_pwm = -1800 - ((POSITION_LIMIT_MIN + POSITION_LIMIT_MARGIN) - Encoder) * 3;
		wall_pwm = clamp_int(wall_pwm, -6200, -1800);
		if (moto > wall_pwm)
			moto = wall_pwm;
	}
	return moto;
}

static void Auto_run_SwingUp_BangBang(u8 *speed)
{
	static u8 bang_count = 0;
	static u8 in_window = 0;
	static int bang_dir = 1;
	int bang_pwm;
	u8 bang_ticks;

	if (bangbang_reset_request)
	{
		bang_count = 0;
		in_window = 0;
		bangbang_reset_request = 0;
	}

	if (((Angle_Balance > (ANGLE_MIDDLE - SWINGUP_TARGET_WINDOW)) && (Angle_Balance < (ANGLE_MIDDLE + SWINGUP_TARGET_WINDOW))) &&
		((D_Angle_Balance > SWINGUP_TARGET_DANGLE_MAX) || (D_Angle_Balance < -SWINGUP_TARGET_DANGLE_MAX)))
	{
		bang_count = 0;
		in_window = 0;
		Moto = 0;
		return;
	}

	bang_pwm = ((*speed) > 1) ? 6500 : 6900;
	bang_ticks = ((*speed) > 1) ? 18 : 34;

	Target_Position = swingup_center;

	if (bang_count > 0)
	{
		Moto = bang_dir * bang_pwm;
		bang_count--;
		return;
	}

	// Moto = Position_PID(Encoder, Target_Position);
	Moto = 0;

	if ((Angle_Balance > (ANGLE_ORIGIN - 120) && Angle_Balance < (ANGLE_ORIGIN + 120)))
	{
		if (in_window == 0)
		{
			in_window = 1;
			bang_dir = (D_Angle_Balance >= 0) ? -1 : 1;
			bang_count = bang_ticks;
		}
	}
	else if ((Angle_Balance < (ANGLE_ORIGIN - 200)) || (Angle_Balance > (ANGLE_ORIGIN + 200)))
	{
		in_window = 0;
	}
}

static int Auto_run_SwingUp_Sine(void)
{
	static u32 tick = 0;
	static float pos_bias = 0.0f;
	static float last_pos_bias = 0.0f;
	float t;
	float env;
	float x_ref;
	float target;
	float err;
	float derr;
	float out;
	int pwm;

	if (sine_reset_request)
	{
		tick = 0;
		pos_bias = 0.0f;
		last_pos_bias = 0.0f;
		sine_reset_request = 0;
	}

	t = ((float)tick) * CONTROL_TS;
	env = 1.0f - expf(-t / SWINGUP_SINE_TAU_S);
	x_ref = SWINGUP_SINE_A_COUNTS * env * sinf(SWINGUP_SINE_OMEGA_RAD_S * t);
	target = (float)POSITION_MIDDLE + x_ref;

	err = (float)Encoder - target;
	pos_bias *= 0.8f;
	pos_bias += err * 0.2f;
	derr = pos_bias - last_pos_bias;
	last_pos_bias = pos_bias;

	out = pos_bias * SWINGUP_SINE_KP + derr * SWINGUP_SINE_KD;
	pwm = (int)out;

	if (pwm > SWINGUP_SINE_PWM_LIMIT)
		pwm = SWINGUP_SINE_PWM_LIMIT;
	if (pwm < -SWINGUP_SINE_PWM_LIMIT)
		pwm = -SWINGUP_SINE_PWM_LIMIT;

	tick++;
	return pwm;
}

static int Auto_run_SwingUp_Adaptive(void)
{
	static u16 seed_tick = 0;
	static u16 age_tick = 0;
	static u16 startup_tick = 0;
	static u16 stall_check_tick = 0;
	static u16 stall_boost_tick = 0;
	static int peak_angle = 0;
	static int stall_last_peak = 0;
	static int last_moto = 0;
	static long last_encoder = POSITION_MIDDLE;
	int theta;
	int dtheta;
	int abs_theta;
	int abs_dtheta;
	int dir;
	int pwm;
	long pos_err;
	long denc;
	int center_limit;
	int center_corr;
	int moto;

	if (adaptive_reset_request)
	{
		seed_tick = 0;
		age_tick = 0;
		startup_tick = 0;
		stall_check_tick = 0;
		stall_boost_tick = 0;
		peak_angle = 0;
		stall_last_peak = 0;
		last_moto = 0;
		last_encoder = Encoder;
		adaptive_reset_request = 0;
	}

	theta = (int)(Angle_Balance - ANGLE_ORIGIN);
	dtheta = (int)D_Angle_Balance;
	abs_theta = myabs(theta);
	abs_dtheta = myabs(dtheta);
	pos_err = Encoder - swingup_center;
	denc = Encoder - last_encoder;
	last_encoder = Encoder;
	if (abs_theta > peak_angle)
		peak_angle = abs_theta;

	if (pos_err > (SWINGUP_ADAPTIVE_HALF_RANGE - SWINGUP_ADAPTIVE_SAFE_MARGIN))
		return slew_int(SWINGUP_ADAPTIVE_CENTER_PWM, &last_moto, SWINGUP_ADAPTIVE_PWM_SLEW);
	if (pos_err < -(SWINGUP_ADAPTIVE_HALF_RANGE - SWINGUP_ADAPTIVE_SAFE_MARGIN))
		return slew_int(-SWINGUP_ADAPTIVE_CENTER_PWM, &last_moto, SWINGUP_ADAPTIVE_PWM_SLEW);

	if ((startup_tick < SWINGUP_STARTUP_BOOST_TICKS) && (abs_theta < 650) && (abs_dtheta < 260))
	{
		dir = ((startup_tick / SWINGUP_STARTUP_SEED_TICKS) & 0x01) ? 1 : -1;
		startup_tick++;
		seed_tick++;
		pwm = dir * SWINGUP_STARTUP_BOOST_PWM;
		center_corr = (int)((float)pos_err * SWINGUP_ADAPTIVE_CENTER_KP + (float)denc * SWINGUP_ADAPTIVE_CENTER_KD);
		center_corr = clamp_int(center_corr, -SWINGUP_ADAPTIVE_CENTER_CORR_LIMIT, SWINGUP_ADAPTIVE_CENTER_CORR_LIMIT);
		if (age_tick < 3000)
			age_tick++;
		return slew_int(clamp_int(pwm + center_corr, -SWINGUP_ADAPTIVE_PWM_MAX, SWINGUP_ADAPTIVE_PWM_MAX), &last_moto, SWINGUP_ADAPTIVE_PWM_SLEW);
	}
	else if (startup_tick < 60000)
	{
		startup_tick++;
	}

	if (++stall_check_tick >= SWINGUP_STALL_CHECK_TICKS)
	{
		if ((age_tick > SWINGUP_STARTUP_BOOST_TICKS) &&
			(peak_angle < SWINGUP_STALL_PEAK_LIMIT) &&
			((peak_angle - stall_last_peak) < SWINGUP_STALL_MIN_PEAK_GAIN))
		{
			stall_boost_tick = SWINGUP_STALL_BOOST_TICKS;
		}
		stall_last_peak = peak_angle;
		stall_check_tick = 0;
	}

	if ((abs_theta < 100) && (abs_dtheta < 18))
	{
		dir = ((seed_tick / SWINGUP_ADAPTIVE_SEED_TICKS) & 0x01) ? 1 : -1;
		seed_tick++;
		if (stall_boost_tick > 0)
		{
			pwm = dir * SWINGUP_STALL_BOOST_PWM;
			stall_boost_tick--;
		}
		else
		{
			pwm = dir * SWINGUP_ADAPTIVE_SEED_PWM;
		}
		center_corr = (int)((float)pos_err * SWINGUP_ADAPTIVE_CENTER_KP + (float)denc * SWINGUP_ADAPTIVE_CENTER_KD);
		center_corr = clamp_int(center_corr, -SWINGUP_ADAPTIVE_CENTER_CORR_LIMIT, SWINGUP_ADAPTIVE_CENTER_CORR_LIMIT);
		if (age_tick < 3000)
			age_tick++;
		return slew_int(clamp_int(pwm + center_corr, -SWINGUP_ADAPTIVE_PWM_MAX, SWINGUP_ADAPTIVE_PWM_MAX), &last_moto, SWINGUP_ADAPTIVE_PWM_SLEW);
	}

	if (dtheta >= 0)
		dir = -1;
	else
		dir = 1;

	pwm = SWINGUP_ADAPTIVE_PWM_MIN + peak_angle * 2 + age_tick / 2;
	if (abs_theta > 900)
		pwm += 700;
	if (abs_theta > 1450)
		pwm += 500;
	pwm = clamp_int(pwm, SWINGUP_ADAPTIVE_PWM_MIN, SWINGUP_ADAPTIVE_PWM_MAX);

	if (abs_theta > 1750)
		pwm = clamp_int(pwm, 5200, SWINGUP_ADAPTIVE_PWM_MAX);
	if (stall_boost_tick > 0)
	{
		if (pwm < SWINGUP_STALL_BOOST_PWM)
			pwm = SWINGUP_STALL_BOOST_PWM;
		stall_boost_tick--;
	}

	if (age_tick < 3000)
		age_tick++;

	moto = dir * pwm;
	center_limit = (abs_theta > 1500) ? SWINGUP_ADAPTIVE_CENTER_CORR_TOP_LIMIT : SWINGUP_ADAPTIVE_CENTER_CORR_LIMIT;
	center_corr = (int)((float)pos_err * SWINGUP_ADAPTIVE_CENTER_KP + (float)denc * SWINGUP_ADAPTIVE_CENTER_KD);
	center_corr = clamp_int(center_corr, -center_limit, center_limit);

	return slew_int(clamp_int(moto + center_corr, -SWINGUP_ADAPTIVE_PWM_MAX, SWINGUP_ADAPTIVE_PWM_MAX), &last_moto, SWINGUP_ADAPTIVE_PWM_SLEW);
}

static int Auto_run_SwingUp_Pwm(void)
{
#if (SWINGUP_USE_SINE)
	return Auto_run_SwingUp_Sine();
#elif (SWINGUP_USE_ADAPTIVE)
	return Auto_run_SwingUp_Adaptive();
#else
	static u8 fallback_speed = 1;
	Auto_run_SwingUp_BangBang(&fallback_speed);
	return Moto;
#endif
}

static int Capture_StateFeedback(void)
{
	static long last_enc = POSITION_MIDDLE;
	long x;
	long dx;
	int theta;
	int dtheta;
	int pos_limit;
	int u;

	x = Encoder - swingup_center;
	dx = Encoder - last_enc;
	last_enc = Encoder;
	theta = (int)(Angle_Balance - ANGLE_MIDDLE);
	dtheta = (int)D_Angle_Balance;

	pos_limit = (myabs(theta) < 280) ? CAPTURE_STATE_POS_LIMIT_NEAR : CAPTURE_STATE_POS_LIMIT_WIDE;
	u = -(theta * CAPTURE_STATE_K_THETA) - (dtheta * CAPTURE_STATE_K_DTHETA);
	u += clamp_int((int)(x * CAPTURE_STATE_K_X + dx * CAPTURE_STATE_K_DX), -pos_limit, pos_limit);
	return clamp_int(u, -6900, 6900);
}
/**************************************************************************
**************************************************************************/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim == (&htim1))
	{
		if (delay_flag == 1)
		{
			if (++delay_50 == 10)
				delay_50 = 0, delay_flag = 0;
		}
		Encoder = Read_Encoder(4);
		Angle_Balance = Get_Adc_Average(3, 10);
		Get_D_Angle_Balance();

		if (balance_only_mode && (Flag_Stop == 0))
		{
			if (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) > SWINGUP_CAPTURE_EXIT_WINDOW)
			{
				Moto = 0;
				Set_Pwm(0);
			}
			else
			{
				Position_Zero = swingup_center;
				Balance_Pwm = Balance(Angle_Balance);
				if (++Position_Target > 4)
					Position_Pwm = Position(Encoder), Position_Target = 0;
				Position_Pwm = clamp_int(Position_Pwm, -SWINGUP_POSITION_PWM_LIMIT, SWINGUP_POSITION_PWM_LIMIT);
				Moto = Balance_Pwm + Position_Pwm;
				Moto = Track_Wall_Limit(Moto);
				Moto = clamp_int(Moto, -6900, 6900);
				Set_Pwm(Moto);
			}
		}
		else if (auto_run == 1)
		{
			if (Flag_Stop == 0)
			{
				if ((boundary_recover_state == 0) &&
					(myabs((int)(Angle_Balance - ANGLE_MIDDLE)) > SWINGUP_CAPTURE_EXIT_WINDOW) &&
					((Encoder >= (POSITION_LIMIT_MAX - POSITION_LIMIT_MARGIN)) ||
					 (Encoder <= (POSITION_LIMIT_MIN + POSITION_LIMIT_MARGIN))))
				{
					boundary_recover_state = 1;
					boundary_center_count = 0;
					swingup_reset_request = 1;
				}

				if (boundary_recover_state == 1)
				{
					Moto = Position_PID(Encoder, POSITION_MIDDLE);
					if (Moto > 3600)
						Moto = 3600;
					if (Moto < -3600)
						Moto = -3600;

					if (myabs(Encoder - POSITION_MIDDLE) < 100)
					{
						if (++boundary_center_count > 50)
						{
							boundary_recover_state = 0;
							boundary_center_count = 0;
							autorun_step0 = 0;
						}
					}
					else
						boundary_center_count = 0;

					Set_Pwm(Moto);
				}
				else
				{
					Find_Zero();
					if (autorun_step0 == 1)
						Auto_run();
					Moto = Track_Wall_Limit(Moto);
					Xianfu_Pwm();
					Set_Pwm(Moto);
				}
			}
		}
		else
		{
			// Set_Pwm(Moto);
		}
	}

	if (Flag_Stop == 1)
	{
		Moto = 0;
		Set_Pwm(0);
	}

	Voltage = Get_battery_volt();
	Key();
}

/**************************************************************************
**************************************************************************/
int Balance(float Angle)
{
	Bias = Angle - ZHONGZHI;
	D_Bias = Bias - Last_Bias;
	balance = -Balance_KP * Bias - D_Bias * Balance_KD;
	Last_Bias = Bias;
	return balance;
}

/**************************************************************************
**************************************************************************/
int Position(int Encoder)
{
	Position_Least = Encoder - Position_Zero; //===
	Position_Bias *= 0.8;
	Position_Bias += Position_Least * 0.2;
	Position_Differential = Position_Bias - Last_Position;
	Last_Position = Position_Bias;
	Position_PWM = Position_Bias * Position_KP + Position_Differential * Position_KD;
	return Position_PWM;
}

/**************************************************************************
**************************************************************************/
void Set_Pwm(int moto)
{
	if (moto < 0)
		BIN2 = 1, BIN1 = 0;
	else
		BIN2 = 0, BIN1 = 1;
	PWMB = myabs(moto);
}

/**************************************************************************
**************************************************************************/
void Xianfu_Pwm(void)
{
	int Amplitude = 6900;
	if (Moto < -Amplitude)
		Moto = -Amplitude;
	if (Moto > Amplitude)
		Moto = Amplitude;
}
/**************************************************************************
**************************************************************************/
void Key(void)
{
	int position = 1040;
	static int tmp, flag, count;
	tmp = click_N_Double(100);

	if (tmp == 1)
		flag = 1; //++
	if (tmp == 2)
		flag = 2; //--

	if (flag == 1)
	{
		Position_Zero += 4;
		count += 4;
		if (count == position)
			flag = 0, count = 0;
	}
	if (flag == 2)
	{
		Position_Zero -= 4;
		count += 4;
		if (count == position)
			flag = 0, count = 0;
	}

	if (Long_Press_KEY2() == 1)
	{
		Position_Zero = 10000;
		auto_run = !auto_run;
	}

	if (Flag_Stop == 1)
	{
		if (auto_run == 1)
		{
			LED = 0;
		}

		else if (auto_run == 0)
			LED = 1;
	}
}

/**************************************************************************
**************************************************************************/
u8 Turn_Off(int voltage)
{
	u8 temp;
	if (1 == Flag_Stop)
	{
		Flag_Stop = 1;
		temp = 1;
		BIN1 = 0;
		BIN2 = 0;
	}
	else
		temp = 0;

	if (!(Angle_Balance > (ZHONGZHI - 500) && Angle_Balance < (ZHONGZHI + 500)) || (voltage < 700))
	{
		Flag_Stop = 1;
		temp = 1;
	}

	return temp;
}

/**************************************************************************
**************************************************************************/
int myabs(int a)
{
	int temp;
	if (a < 0)
		temp = -a;
	else
		temp = a;
	return temp;
}

/**************************************************************************
**************************************************************************/
void Find_Zero(void)
{
	static float count;

	if (autorun_step0 == 0)
	{
		Position_Zero = swingup_center;

		Balance_Pwm = Balance(Angle_Balance + 2070) / 8;
		Position_Pwm = Pre_Position(Encoder);

		if (Encoder < swingup_center)
			Moto = Incremental_PI(Encoder, swingup_center);
		else
			Moto = -Balance_Pwm + Position_Pwm;

		if (Angle_Balance < (ANGLE_ORIGIN + 300) && Angle_Balance > (ANGLE_ORIGIN - 300) && (Encoder > (swingup_center - 80) && Encoder < (swingup_center + 80)))
			count++;
		if (Angle_Balance < (ANGLE_ORIGIN + 300) && Angle_Balance > (ANGLE_ORIGIN - 300))
			count += 0.1;
		if (count > 80)
			autorun_step0 = 1, autorun_step1 = 0, Moto = 0, Target_Position = swingup_center - 668;
	}

	if (Moto > 2500)
		Moto = 2500;
	if (Moto < -2500)
		Moto = -2500;
Set_Pwm(Moto);
}

/**************************************************************************
**************************************************************************/
void Auto_run(void)
{
	static u8 speed = 1;
	static u8 help_count = 0;
	static u16 pid_adjust = 0;
	static u8 swingup_brake_active = 0;
	static u16 swingup_brake_count = 0;
	static u8 blend_active = 0;
	static u16 blend_count = 0;
	static u16 blend_total = 0;
	static u8 capture_active = 0;
	static u8 capture_exit_count = 0;
	static u8 balance_lost_count = 0;

	if (swingup_reset_request)
	{
		speed = 1;
		help_count = 0;
		pid_adjust = 0;
		swingup_brake_active = 0;
		swingup_brake_count = 0;
		blend_active = 0;
		blend_count = 0;
		capture_active = 0;
		capture_exit_count = 0;
		balance_lost_count = 0;
		blend_total = (u16)(SWINGUP_BLEND_TIME_S / CONTROL_TS);
		if (blend_total < 1)
			blend_total = 1;
		success_count = 0;
		wait_count = 0;
		left = 0;
		right = 0;
		success_flag = 0;
		autorun_step0 = 0;
		autorun_step1 = 1;
		autorun_step2 = 0;
		bangbang_reset_request = 1;
		sine_reset_request = 1;
		adaptive_reset_request = 1;
		swingup_reset_request = 0;
	}

	if (blend_total == 0)
	{
		blend_total = (u16)(SWINGUP_BLEND_TIME_S / CONTROL_TS);
		if (blend_total < 1)
			blend_total = 1;
	}

	if (autorun_step1 == 0)
	{
		if (blend_active)
		{
			int swing_pwm;
			int balance_pwm;
			float s;
			float w;

			if (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) > SWINGUP_BLEND_ABORT_ANGLE_WINDOW)
			{
				blend_active = 0;
				blend_count = 0;
				success_count = 0;
				sine_reset_request = 1;
			}
			else
			{
				swing_pwm = Auto_run_SwingUp_Pwm();
				balance_pwm = Capture_StateFeedback();

				if (blend_count >= blend_total)
				{
					blend_active = 0;
					blend_count = 0;
					autorun_step1 = 1;
					success_flag = 1;
					wait_count = 0;
					Moto = balance_pwm;
				}
				else
				{
					s = (float)blend_count / (float)blend_total;
					w = s * s * (3.0f - 2.0f * s);
					Moto = (int)(w * (float)balance_pwm + (1.0f - w) * (float)swing_pwm);
					blend_count++;
				}
			}
		}
		else
		{
			if (SWINGUP_USE_BRAKE && swingup_brake_active)
			{
				Moto = 0;
				if ((myabs((int)(Angle_Balance - ANGLE_ORIGIN)) < SWINGUP_BRAKE_RELEASE_ANGLE_WINDOW) &&
					(myabs((int)D_Angle_Balance) < SWINGUP_BRAKE_DANGLE_OFF))
				{
					if (++swingup_brake_count > SWINGUP_BRAKE_OFF_COUNT)
					{
						swingup_brake_active = 0;
						swingup_brake_count = 0;
						speed = 1;
						bangbang_reset_request = 1;
					}
				}
				else
				{
					swingup_brake_count = 0;
				}
			}
			else if (SWINGUP_USE_BRAKE &&
					 (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) < SWINGUP_BRAKE_ANGLE_WINDOW) &&
					 (myabs((int)D_Angle_Balance) > SWINGUP_BRAKE_DANGLE_ON))
			{
				swingup_brake_active = 1;
				swingup_brake_count = 0;
				speed = 1;
				bangbang_reset_request = 1;
				adaptive_reset_request = 1;
				Moto = 0;
			}
			else if (capture_active || (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) < SWINGUP_CAPTURE_ENTRY_WINDOW))
			{
				int top_err;
				int top_speed;

				capture_active = 1;
				bangbang_reset_request = 1;
				adaptive_reset_request = 1;
				Balance_KP = BALANCE_CAPTURE_KP, Balance_KD = BALANCE_CAPTURE_KD, Position_KP = POSITION_CAPTURE_KP, Position_KD = POSITION_CAPTURE_KD;
				top_err = myabs((int)(Angle_Balance - ANGLE_MIDDLE));
				top_speed = myabs((int)D_Angle_Balance);

				if ((top_err < SWINGUP_TOP_BRAKE_WINDOW) && (top_speed > SWINGUP_TOP_BRAKE_DANGLE))
				{
					Moto = Capture_StateFeedback();
					Moto = clamp_int(Moto, -SWINGUP_TOP_BRAKE_PWM_LIMIT, SWINGUP_TOP_BRAKE_PWM_LIMIT);
				}
				else
				{
					Balance_Pwm = Balance(Angle_Balance);
					if (++Position_Target > 4)
						Position_Pwm = Position(Encoder), Position_Target = 0;
					Position_Pwm = clamp_int(Position_Pwm, -SWINGUP_POSITION_PWM_LIMIT, SWINGUP_POSITION_PWM_LIMIT);
					Moto = Balance_Pwm + Position_Pwm;
				}

				if (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) > SWINGUP_CAPTURE_EXIT_WINDOW)
				{
					if (++capture_exit_count > SWINGUP_CAPTURE_EXIT_COUNT)
					{
						capture_active = 0;
						capture_exit_count = 0;
						success_count = 0;
						adaptive_reset_request = 1;
					}
				}
				else
					capture_exit_count = 0;
			}
			else
			{
				Moto = Auto_run_SwingUp_Pwm();
			}

			if (!swingup_brake_active && (Angle_Balance < (ANGLE_MIDDLE + 385) && Angle_Balance > (ANGLE_MIDDLE - 385)))
			{
				speed++;
			}

			if (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) < CAPTURE_LOCK_ANGLE_WINDOW &&
				(Encoder > (swingup_center - SWINGUP_ADAPTIVE_HALF_RANGE)) &&
				(Encoder < (swingup_center + SWINGUP_ADAPTIVE_HALF_RANGE)) &&
				(myabs((int)D_Angle_Balance) < CAPTURE_LOCK_DANGLE_MAX))
			{
				if (!swingup_brake_active)
					speed++;
				success_count++;
			}
			else
				success_count = 0;

			if (success_count > SWINGUP_CAPTURE_COUNT)
			{
				blend_active = 1;
				blend_count = 0;
				Position_Zero = swingup_center;
				Position_Target = 0;
				help_count = 1;
				pid_adjust = 0;
				capture_active = 0;
				capture_exit_count = 0;
				swingup_brake_active = 0;
				swingup_brake_count = 0;
				Balance_KP = BALANCE_CAPTURE_KP, Balance_KD = BALANCE_CAPTURE_KD, Position_KP = POSITION_CAPTURE_KP, Position_KD = POSITION_CAPTURE_KD;
				sine_reset_request = 1;
			}

			if (Moto > 6900)
				Moto = 6900;
			if (Moto < -6900)
				Moto = -6900;
		}
	}

	else if (success_flag == 1)
	{

		if (wait_count == 0)
		{
			Position_Zero = swingup_center;
			Balance_KP = BALANCE_CAPTURE_KP;
			Balance_KD = BALANCE_CAPTURE_KD;
			Position_KP = POSITION_CAPTURE_KP;
			Position_KD = POSITION_CAPTURE_KD;
		}
		Balance_KP = BALANCE_CAPTURE_KP;
		Balance_KD = BALANCE_CAPTURE_KD;
		Position_KP = POSITION_CAPTURE_KP;
		Position_KD = POSITION_CAPTURE_KD;
		Balance_Pwm = Balance(Angle_Balance);
		if (++Position_Target > 4)
			Position_Pwm = Position(Encoder), Position_Target = 0;
		Moto = Balance_Pwm + Position_Pwm;

		if (myabs((int)(Angle_Balance - ANGLE_MIDDLE)) > BALANCE_RESTART_ANGLE_WINDOW)
		{
			if (++balance_lost_count > BALANCE_RESTART_COUNT)
			{
				success_flag = 0;
				autorun_step1 = 0;
				blend_active = 0;
				blend_count = 0;
				capture_active = 0;
				capture_exit_count = 0;
				success_count = 0;
				wait_count = 0;
				balance_lost_count = 0;
				bangbang_reset_request = 1;
				sine_reset_request = 1;
				adaptive_reset_request = 1;
				Moto = 0;
				return;
			}
		}
		else
		{
			balance_lost_count = 0;
		}

		wait_count++;
		if (wait_count > 100 && wait_count < 2000)
		{
			if (Position_Zero > swingup_center)
				Position_Zero--;
			else if (Position_Zero < swingup_center)
				Position_Zero++;
		}
		if (wait_count > 2000)
			wait_count = 2001;

		if (help_count == 0)
		{
			pid_adjust++;
			if (pid_adjust % 100 == 0)
			{
				Balance_KP += 10;
				Balance_KD += 10;
				Position_KP += 0.5;
				Position_KD += 10;
			}
			if (Balance_KP > 400)
				Balance_KP = 400;
			if (Balance_KD > 400)
				Balance_KD = 400;
			if (Position_KP > 20)
				Position_KP = 20;
			if (Position_KD > 300)
				Position_KD = 300;
			if (Balance_KP == 400 && Balance_KD == 400 && Position_KP == 20 && Position_KD == 300)
				help_count = 1;
		}

	}
}
/**************************************************************************
**************************************************************************/
int Incremental_PI(int Encoder, int Target)
{
	static float Bias, Pwm, Last_bias;
	Bias = Encoder - Target;
	Pwm += 10 * (Bias - Last_bias) / 20 + 10 * Bias / 20;
	Last_bias = Bias;
	return Pwm;
}

/**************************************************************************
**************************************************************************/
void Get_D_Angle_Balance(void)
{
	if (++D_Count > 5)
	{
		D_Angle_Balance = Mean_Filter(Angle_Balance - Last_Angle_Balance);
		Last_Angle_Balance = Angle_Balance;
		D_Count = 0;
	}
}

/**************************************************************************
**************************************************************************/
int Mean_Filter(int sensor)
{
	u8 i;
	s32 Sum_Speed = 0;
	s16 Filter_Speed;
	static s16 Speed_Buf[FILTERING_TIMES] = {0};
	for (i = 1; i < FILTERING_TIMES; i++)
	{
		Speed_Buf[i - 1] = Speed_Buf[i];
	}
	Speed_Buf[FILTERING_TIMES - 1] = sensor;

	for (i = 0; i < FILTERING_TIMES; i++)
	{
		Sum_Speed += Speed_Buf[i];
	}
	Filter_Speed = (s16)(Sum_Speed / FILTERING_TIMES); //
	return Filter_Speed;
}

/**************************************************************************
**************************************************************************/
int Position_PID(int Encoder, int Target)
{

	Position_Least = Encoder - Target; //===
	Position_Bias *= 0.8;
	Position_Bias += Position_Least * 0.2;
	Position_Differential = Position_Bias - Last_Position;
	Last_Position = Position_Bias;
	Position_PWM = Position_Bias * Position_KP + Position_Differential * Position_KD;
	return Position_PWM;
}

/**************************************************************************
**************************************************************************/
int Pre_Position(int Encoder)
{
	static float Position_PWM, Last_Position, Position_Bias, Position_Differential;
	Position_Bias = Encoder - Position_Zero;
	Position_Differential = Position_Bias - Last_Position;
	Last_Position = Position_Bias;
	Position_PWM = Position_Bias * 25 + Position_Differential * 600;
	return Position_PWM;
}
