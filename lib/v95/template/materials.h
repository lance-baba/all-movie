// Names resolve to V09 shader branches. Colours use the existing sRGB helper.
namespace finish {
const M bronze(0xab7950,METAL), steel(0x38444a,METAL);
const M limestone(0xd1ba9b,ROCK), slate(0x615c54,ROCK);
const M ash(0xb37d54,WOOD), concrete(0xb6b2aa,CONCRETE);
const M window(0x739ea8,GLASS), pool(0x306871,WATER);
// V09 traces a rippled surface. The caller builds its boundary and shore.
void water(V centre,float width,float length){
 panel(centre,X*width,Z*length,pool);
}
}
