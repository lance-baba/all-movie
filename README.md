# 先别费劲 · 中文配音技能 v1.1

[使用说明和声音样本](skills/series-voice/SKILL.md) · [调教手册](skills/series-voice/references/direction.md)

新片默认用自然普通话。保留原班声线，用停顿、重音和语速表现情绪。补录也要和前后句一起听，有突兀的口音就重录。

单独下载本分支即可，不依赖原片目录。安装到支持 SKILL.md 的 Agent 时，复制整个 skills/series-voice 目录到该 Agent 的技能目录。Codex 项目可放在 .agents/skills/series-voice。

```bash
git clone --depth 1 --single-branch --branch skills/series-voice https://github.com/lance-baba/all-movie.git voice-kit
cd voice-kit/skills/series-voice
python3 scripts/dub.py examples/dialogue.json --out takes --dry-run
```

可给 Agent 的任务示例

> 使用 $series-voice，男主 Dylan，女主 Serena。先对照样本，按每句的情绪写表演指令。每句出两个版本，保留干声和选音记录，标明哪些还需人工试听。
