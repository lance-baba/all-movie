# 手机播放页复核

[《各有各的好处》高清版](https://lance-baba.github.io/all-movie/shake-shake-720/)

页面对应 gh-pages 提交 e4c9771c3b7285803c48edc9464b3feedcabf1f1。页面、封面、发布文字及 MP4 均返回 200，逐字节比对通过，见 online.sha256。独立请求视频开头的 1024 字节返回 206，内容与母版相同。

Chromium 以 390 × 844 模拟手机视口，线上静音播放 20 秒至结束，随后跳回 8.5 秒。320、390、844 像素宽度均无横向溢出。详见 playback.json。未在手机真机上验证。
