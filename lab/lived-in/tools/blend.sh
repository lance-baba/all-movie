set -eu
export BLENDER_USER_CONFIG="$D/blender-config"
mkdir -p "$BLENDER_USER_CONFIG" studio
for key in ${ONLY:-school mall sea dunes snow stop depot fruit}
do
 blender -b --factory-startup --python-exit-code 1 --python tools/studio.py -- "$key" > "$D/$key-build.log" 2>&1 || { tail -12 "$D/$key-build.log";exit 1; }
 blender -b "$D/interchange/$key.blend" --python-exit-code 1 --python tools/check_blend.py > "$D/$key-check.log" 2>&1 || { tail -12 "$D/$key-check.log";exit 1; }
 grep PASS "$D/$key-check.log"
 cp "$D/interchange/$key.blend" studio/
done
(cd studio; sha256sum *.blend >CHECKSUMS;sha256sum -c CHECKSUMS)
