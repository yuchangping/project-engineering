#include <glad/gl.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <array>
#include <cmath>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr int kWindowWidth = 800;
constexpr int kWindowHeight = 600;
constexpr float kPi = 3.14159265358979323846f;
constexpr float kMoveSpeed = 1.2f;
constexpr float kRotateSpeed = 80.0f;
constexpr float kScaleSpeed = 0.8f;
constexpr float kPositionLimit = 2.0f;
constexpr float kMinScale = 0.25f;
constexpr float kMaxScale = 2.5f;
constexpr const char* kTexturePath = "assets/student_info_texture.png";
constexpr int kGuideStepCount = 16;

struct Vec3 {
    float x;
    float y;
    float z;
};

constexpr Vec3 kDefaultPosition{0.0f, 0.0f, 0.0f};
constexpr Vec3 kDefaultRotation{-25.0f, -30.0f, 0.0f};
constexpr float kDefaultScale = 1.0f;

struct Mat4 {
    std::array<float, 16> values{};

    static Mat4 identity() {
        Mat4 result{};
        result.values[0] = 1.0f;
        result.values[5] = 1.0f;
        result.values[10] = 1.0f;
        result.values[15] = 1.0f;
        return result;
    }

    const float* data() const {
        return values.data();
    }
};

float radians(float degrees) {
    return degrees * kPi / 180.0f;
}

Vec3 normalize(Vec3 value) {
    const float length = std::sqrt(value.x * value.x + value.y * value.y + value.z * value.z);
    if (length == 0.0f) {
        return {0.0f, 0.0f, 0.0f};
    }
    return {value.x / length, value.y / length, value.z / length};
}

float clamp(float value, float minValue, float maxValue) {
    if (value < minValue) {
        return minValue;
    }
    if (value > maxValue) {
        return maxValue;
    }
    return value;
}

Mat4 multiply(const Mat4& left, const Mat4& right) {
    Mat4 result{};
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int index = 0; index < 4; ++index) {
                sum += left.values[index * 4 + row] * right.values[column * 4 + index];
            }
            result.values[column * 4 + row] = sum;
        }
    }
    return result;
}

Mat4 translate(const Mat4& matrix, Vec3 offset) {
    Mat4 transform = Mat4::identity();
    transform.values[12] = offset.x;
    transform.values[13] = offset.y;
    transform.values[14] = offset.z;
    return multiply(matrix, transform);
}

Mat4 scaleMatrix(const Mat4& matrix, Vec3 scale) {
    Mat4 transform = Mat4::identity();
    transform.values[0] = scale.x;
    transform.values[5] = scale.y;
    transform.values[10] = scale.z;
    return multiply(matrix, transform);
}

Mat4 rotate(const Mat4& matrix, float angleRadians, Vec3 axis) {
    axis = normalize(axis);
    const float c = std::cos(angleRadians);
    const float s = std::sin(angleRadians);
    const float oneMinusC = 1.0f - c;

    Mat4 transform = Mat4::identity();
    transform.values[0] = c + axis.x * axis.x * oneMinusC;
    transform.values[1] = axis.y * axis.x * oneMinusC + axis.z * s;
    transform.values[2] = axis.z * axis.x * oneMinusC - axis.y * s;

    transform.values[4] = axis.x * axis.y * oneMinusC - axis.z * s;
    transform.values[5] = c + axis.y * axis.y * oneMinusC;
    transform.values[6] = axis.z * axis.y * oneMinusC + axis.x * s;

    transform.values[8] = axis.x * axis.z * oneMinusC + axis.y * s;
    transform.values[9] = axis.y * axis.z * oneMinusC - axis.x * s;
    transform.values[10] = c + axis.z * axis.z * oneMinusC;

    return multiply(matrix, transform);
}

Mat4 perspective(float fovRadians, float aspect, float nearPlane, float farPlane) {
    const float tanHalfFov = std::tan(fovRadians / 2.0f);

    Mat4 result{};
    result.values[0] = 1.0f / (aspect * tanHalfFov);
    result.values[5] = 1.0f / tanHalfFov;
    result.values[10] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    result.values[11] = -1.0f;
    result.values[14] = -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane);
    return result;
}

constexpr const char* kVertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec2 texCoord;

void main() {
    gl_Position = projection * view * model * vec4(aPosition, 1.0);
    texCoord = aTexCoord;
}
)";

constexpr const char* kFragmentShaderSource = R"(
#version 330 core
in vec2 texCoord;

out vec4 fragmentColor;

uniform sampler2D texture1;

void main() {
    fragmentColor = texture(texture1, texCoord);
}
)";

constexpr const char* kBrokenFragmentShaderSource = R"(
#version 330 core
in vec2 texCoord;

out vec4 fragmentColor;

uniform sampler2D texture1;

void main() {
    fragmentColor = texture(texture1, texCoord)
}
)";

constexpr const char* kOverlayVertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec2 aPosition;
layout (location = 1) in vec2 aTexCoord;

out vec2 texCoord;

void main() {
    gl_Position = vec4(aPosition, 0.0, 1.0);
    texCoord = aTexCoord;
}
)";

constexpr const char* kOverlayFragmentShaderSource = R"(
#version 330 core
in vec2 texCoord;

out vec4 fragmentColor;

uniform sampler2D overlayTexture;

void main() {
    fragmentColor = texture(overlayTexture, texCoord);
}
)";

struct GuideStep {
    int key;
    const char* texturePath;
};

const std::array<GuideStep, kGuideStepCount> kGuideSteps{{
    {GLFW_KEY_A, "assets/guide_00.png"},
    {GLFW_KEY_D, "assets/guide_01.png"},
    {GLFW_KEY_W, "assets/guide_02.png"},
    {GLFW_KEY_S, "assets/guide_03.png"},
    {GLFW_KEY_Q, "assets/guide_04.png"},
    {GLFW_KEY_E, "assets/guide_05.png"},
    {GLFW_KEY_I, "assets/guide_06.png"},
    {GLFW_KEY_K, "assets/guide_07.png"},
    {GLFW_KEY_J, "assets/guide_08.png"},
    {GLFW_KEY_L, "assets/guide_09.png"},
    {GLFW_KEY_U, "assets/guide_10.png"},
    {GLFW_KEY_O, "assets/guide_11.png"},
    {GLFW_KEY_Z, "assets/guide_12.png"},
    {GLFW_KEY_X, "assets/guide_13.png"},
    {GLFW_KEY_R, "assets/guide_14.png"},
    {GLFW_KEY_ESCAPE, "assets/guide_15.png"},
}};

void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window, Vec3& position, Vec3& rotation, float& scaleValue, float deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }

    const float moveAmount = kMoveSpeed * deltaTime;
    const float rotateAmount = kRotateSpeed * deltaTime;
    const float scaleAmount = kScaleSpeed * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        position.x -= moveAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        position.x += moveAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        position.y -= moveAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        position.y += moveAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        position.z -= moveAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        position.z += moveAmount;
    }

    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) {
        rotation.x += rotateAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) {
        rotation.x -= rotateAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) {
        rotation.y -= rotateAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) {
        rotation.y += rotateAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS) {
        rotation.z -= rotateAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) {
        rotation.z += rotateAmount;
    }

    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
        scaleValue -= scaleAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        scaleValue += scaleAmount;
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        position = kDefaultPosition;
        rotation = kDefaultRotation;
        scaleValue = kDefaultScale;
    }

    position.x = clamp(position.x, -kPositionLimit, kPositionLimit);
    position.y = clamp(position.y, -kPositionLimit, kPositionLimit);
    position.z = clamp(position.z, -kPositionLimit, kPositionLimit);
    scaleValue = clamp(scaleValue, kMinScale, kMaxScale);
}

unsigned int compileShader(unsigned int shaderType, const char* source, const std::string& label) {
    const unsigned int shader = glCreateShader(shaderType);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        std::array<char, 1024> infoLog{};
        glGetShaderInfoLog(shader, static_cast<GLsizei>(infoLog.size()), nullptr, infoLog.data());
        std::cerr << "[Shader Compile Error] " << label << "\n" << infoLog.data() << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

unsigned int createShaderProgram(const char* vertexSource, const char* fragmentSource) {
    const unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource, "vertex shader");
    if (vertexShader == 0) {
        return 0;
    }

    const unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource, "fragment shader");
    if (fragmentShader == 0) {
        glDeleteShader(vertexShader);
        return 0;
    }

    const unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int success = 0;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        std::array<char, 1024> infoLog{};
        glGetProgramInfoLog(shaderProgram, static_cast<GLsizei>(infoLog.size()), nullptr, infoLog.data());
        std::cerr << "[Shader Link Error]\n" << infoLog.data() << std::endl;
        glDeleteProgram(shaderProgram);
        return 0;
    }

    return shaderProgram;
}

bool hasArgument(int argc, char* argv[], const char* expectedArgument) {
    for (int index = 1; index < argc; ++index) {
        if (std::strcmp(argv[index], expectedArgument) == 0) {
            return true;
        }
    }
    return false;
}

void setMat4(unsigned int shaderProgram, const char* name, const Mat4& matrix) {
    const int location = glGetUniformLocation(shaderProgram, name);
    glUniformMatrix4fv(location, 1, GL_FALSE, matrix.data());
}

unsigned int loadTexture(const char* path) {
    unsigned int texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);

    int width = 0;
    int height = 0;
    int channelCount = 0;
    const std::array<std::string, 2> candidatePaths{{
        path,
        std::string("../") + path,
    }};

    unsigned char* data = nullptr;
    for (const std::string& candidatePath : candidatePaths) {
        data = stbi_load(candidatePath.c_str(), &width, &height, &channelCount, STBI_rgb_alpha);
        if (data != nullptr) {
            break;
        }
    }

    if (data == nullptr) {
        std::cerr << "Failed to load texture: " << path << std::endl;
        glDeleteTextures(1, &texture);
        return 0;
    }

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
    return texture;
}

void updateGuideStep(GLFWwindow* window, int& guideStepIndex, bool& guideKeyWasPressed) {
    if (guideStepIndex >= kGuideStepCount - 1) {
        return;
    }

    const int expectedKey = kGuideSteps[guideStepIndex].key;
    const bool keyPressed = glfwGetKey(window, expectedKey) == GLFW_PRESS;

    if (keyPressed && !guideKeyWasPressed) {
        ++guideStepIndex;
        guideKeyWasPressed = true;
        return;
    }

    if (!keyPressed) {
        guideKeyWasPressed = false;
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    const bool runShaderErrorTest = hasArgument(argc, argv, "--shader-error-test");

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW." << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        kWindowWidth,
        kWindowHeight,
        "OpenGL Transform Texture - Stage 3",
        nullptr,
        nullptr
    );

    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Failed to load OpenGL functions with GLAD." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, kWindowWidth, kWindowHeight);
    glEnable(GL_DEPTH_TEST);

    if (runShaderErrorTest) {
        const unsigned int brokenProgram = createShaderProgram(
            kVertexShaderSource,
            kBrokenFragmentShaderSource
        );
        if (brokenProgram != 0) {
            glDeleteProgram(brokenProgram);
            glfwDestroyWindow(window);
            glfwTerminate();
            std::cerr << "Shader error test unexpectedly succeeded." << std::endl;
            return -1;
        }

        std::cout << "Shader error test completed: compile error log was emitted." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return 0;
    }

    const unsigned int shaderProgram = createShaderProgram(
        kVertexShaderSource,
        kFragmentShaderSource
    );

    if (shaderProgram == 0) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    const unsigned int overlayProgram = createShaderProgram(
        kOverlayVertexShaderSource,
        kOverlayFragmentShaderSource
    );

    if (overlayProgram == 0) {
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    constexpr float vertices[] = {
        // positions           // texture coords
        -0.5f, -0.5f, -0.5f,   0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,   1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,   0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,   1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,   1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,   1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,   1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,   1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,   1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,   1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,   0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f,
    };

    unsigned int vertexArray = 0;
    unsigned int vertexBuffer = 0;

    glGenVertexArrays(1, &vertexArray);
    glGenBuffers(1, &vertexBuffer);

    glBindVertexArray(vertexArray);

    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        5 * sizeof(float),
        reinterpret_cast<void*>(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    constexpr float overlayVertices[] = {
        // positions    // texture coords
        -0.92f,  0.96f, 0.0f, 1.0f,
         0.92f,  0.96f, 1.0f, 1.0f,
         0.92f,  0.58f, 1.0f, 0.0f,
         0.92f,  0.58f, 1.0f, 0.0f,
        -0.92f,  0.58f, 0.0f, 0.0f,
        -0.92f,  0.96f, 0.0f, 1.0f,
    };

    unsigned int overlayVertexArray = 0;
    unsigned int overlayVertexBuffer = 0;
    glGenVertexArrays(1, &overlayVertexArray);
    glGenBuffers(1, &overlayVertexBuffer);

    glBindVertexArray(overlayVertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, overlayVertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(overlayVertices), overlayVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        reinterpret_cast<void*>(2 * sizeof(float))
    );
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    const unsigned int texture = loadTexture(kTexturePath);
    if (texture == 0) {
        glDeleteVertexArrays(1, &vertexArray);
        glDeleteBuffers(1, &vertexBuffer);
        glDeleteVertexArrays(1, &overlayVertexArray);
        glDeleteBuffers(1, &overlayVertexBuffer);
        glDeleteProgram(overlayProgram);
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::array<unsigned int, kGuideStepCount> guideTextures{};
    for (int index = 0; index < kGuideStepCount; ++index) {
        guideTextures[index] = loadTexture(kGuideSteps[index].texturePath);
        if (guideTextures[index] == 0) {
            glDeleteTextures(1, &texture);
            for (int cleanupIndex = 0; cleanupIndex < index; ++cleanupIndex) {
                glDeleteTextures(1, &guideTextures[cleanupIndex]);
            }
            glDeleteVertexArrays(1, &vertexArray);
            glDeleteBuffers(1, &vertexBuffer);
            glDeleteVertexArrays(1, &overlayVertexArray);
            glDeleteBuffers(1, &overlayVertexBuffer);
            glDeleteProgram(overlayProgram);
            glDeleteProgram(shaderProgram);
            glfwDestroyWindow(window);
            glfwTerminate();
            return -1;
        }
    }

    glUseProgram(shaderProgram);
    glUniform1i(glGetUniformLocation(shaderProgram, "texture1"), 0);
    glUseProgram(overlayProgram);
    glUniform1i(glGetUniformLocation(overlayProgram, "overlayTexture"), 0);

    Vec3 position = kDefaultPosition;
    Vec3 rotation = kDefaultRotation;
    float scaleValue = kDefaultScale;
    float lastFrameTime = static_cast<float>(glfwGetTime());
    int guideStepIndex = 0;
    bool guideKeyWasPressed = false;

    while (!glfwWindowShouldClose(window)) {
        const float currentFrameTime = static_cast<float>(glfwGetTime());
        const float deltaTime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        processInput(window, position, rotation, scaleValue, deltaTime);
        updateGuideStep(window, guideStepIndex, guideKeyWasPressed);

        glClearColor(0.08f, 0.10f, 0.14f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        Mat4 model = Mat4::identity();
        model = translate(model, position);
        model = rotate(model, radians(rotation.x), {1.0f, 0.0f, 0.0f});
        model = rotate(model, radians(rotation.y), {0.0f, 1.0f, 0.0f});
        model = rotate(model, radians(rotation.z), {0.0f, 0.0f, 1.0f});
        model = scaleMatrix(model, {scaleValue, scaleValue, scaleValue});

        const Mat4 view = translate(Mat4::identity(), {0.0f, 0.0f, -3.0f});
        const Mat4 projection = perspective(
            radians(45.0f),
            static_cast<float>(kWindowWidth) / static_cast<float>(kWindowHeight),
            0.1f,
            100.0f
        );

        setMat4(shaderProgram, "model", model);
        setMat4(shaderProgram, "view", view);
        setMat4(shaderProgram, "projection", projection);

        glBindVertexArray(vertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glUseProgram(overlayProgram);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, guideTextures[guideStepIndex]);
        glBindVertexArray(overlayVertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vertexArray);
    glDeleteBuffers(1, &vertexBuffer);
    glDeleteVertexArrays(1, &overlayVertexArray);
    glDeleteBuffers(1, &overlayVertexBuffer);
    glDeleteTextures(1, &texture);
    for (unsigned int guideTexture : guideTextures) {
        glDeleteTextures(1, &guideTexture);
    }
    glDeleteProgram(overlayProgram);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
