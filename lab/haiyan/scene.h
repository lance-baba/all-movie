#include "../../lib/v10rc/rig.h"
#include "../../lib/v10rc/coach/grand.h"
#include "../../lib/v10rc/coach/facade.h"
#include "materials.h"
#include "structure.h"
#include "bridge.h"
#include "strait.h"
void layout(){
 sun=V(-.36,-.88,-.14).unit();stepSize=.63;
 shell();gantries();house();bay();
}
