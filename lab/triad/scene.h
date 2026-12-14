void mill();
#include "../../lib/v10rc/rig.h"
#include "../../lib/v10rc/rescue.h"
#include "../../lib/v10rc/rain.h"
#include "../../lib/v10rc/mill.h"
void layout(){
 if(setID==1)rescue();
 if(setID==2)rainCity();
 if(setID==3)mill();
}
