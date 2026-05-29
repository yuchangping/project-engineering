# 运行 GPT Image 2 生成 PPT 页面

当前环境需要先设置 `OPENAI_API_KEY`。设置后在项目根目录运行：

```powershell
$env:OPENAI_API_KEY="你的 API Key"
python "C:\Users\Lenovo\.codex\skills\.system\imagegen\scripts\image_gen.py" generate-batch `
  --input ".\docs\gptimage2_ppt_pages.jsonl" `
  --out-dir ".\docs\GPTImage2生成PPT页面" `
  --concurrency 3 `
  --force
```

输出目录：

```text
docs/GPTImage2生成PPT页面/
```

说明：本机当前未检测到 `OPENAI_API_KEY`，所以我已先生成批量任务文件，补充 Key 后可直接运行上面的命令。
