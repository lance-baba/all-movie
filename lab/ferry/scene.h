#include "../../lib/v10rc/rig.h"
#include "../../lib/v10rc/coach/grand.h"
#include "../../lib/v10rc/coach/facade.h"
#include "materials.h"
#include "lorry.h"
#include "port.h"
void layout(){
 sun=V(-.36,-.88,-.14).unit();stepSize=setID==5?.57:.35;
 if(setID==2||setID==3)road();else if(setID==4)quay();else if(setID==5)shipyard();else monument();
}
