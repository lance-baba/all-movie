// Evaluate the same trajectory functions as the render. No rasterisation needed.
#define main movieEntry
#include "../main.cpp"
#undef main
int main(){
    for(int i=1389;i<=2354;i++){
        mark(i);
        if(night)continue;
        block(0);
        auto actor=actors[0];
        for(int side : {-1,1}){
            auto q=shoe(actor,0,side);
            float b=actor.phase/PI+.5+(side<0?1:0),phase=b-2*floorf(b/2);
            printf("%d %d %.6f %.6f %.6f %.6f %.6f %.6f %.6f %.6f\n",
               i,side,actor.gait,phase,q.pos.x,q.pos.y,q.pos.z,actor.p.y,actor.seated,actor.lean);
        }
    }
    return 0;
}
