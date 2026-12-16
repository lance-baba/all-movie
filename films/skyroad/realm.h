#include "lotus.h"
#include "palace.h"
#include "cloud.h"
#include "storm.h"
#include "summit.h"
void buildRealm(){if(scene==1)grove();else if(scene==2)skyland();else if(scene==3)trial();else citadel();}
void fly(){if(scene==1)second(T);else if(scene==2)third(T);else if(scene==3)fourth(T);else fifth(T);}
