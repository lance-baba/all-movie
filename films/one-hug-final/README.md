# 就抱一下 · 正式版

在本目录使用现有晴窗 GI、字形缓存和 Embree 4。B 指向独立的临时工作目录。以下命令会重建本目录的成片。封面选用零起算的第 491 帧，需在 encode.py 生成默认海报以后替换。

~~~bash
export B="$(mktemp -d /workspace/scratch/hugbuild.XXXXXX)" D=/workspace/scratch/onehug OMP_NUM_THREADS=4 CPLUS_INCLUDE_PATH=/tmp/headers/usr/include SPP=16
mkdir -p "$B"/{stage,frames}
ln -s /tmp/lived/letters "$B/letters"
ln -s /tmp/lived/3/volume.bin "$B/stage/volume.bin"
bash run.sh
python encode.py
python -c 'from PIL import Image; import os; Image.open(os.environ["B"]+"/frames/491.ppm").save("cover.jpg",quality=95,subsampling=0)'
python check.py
python playback.py
~~~

发布文字见 PUBLISH.md。手机播放服务使用 /workspace/shared/hug-review/serve.cjs。打包后在有网络权限的运行环境使用 python playback.py 并传入手机页的本地 HTTP 地址，可以检查真实分段流。发布包只包含成片、封面和纯文本。
