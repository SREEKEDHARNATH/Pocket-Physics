#include "physics.hpp"
#include "app.hpp"
#include "box2d/box2d.h"
#include "box2d/id.h"
#include <iostream>
void delW(b2WorldId* w){
    if (w){
        if (b2World_IsValid(*w)){
            b2DestroyWorld(*w);
        }
        delete w;
    }
}
ppWorld::ppWorld(vec gravity){
    b2WorldId* id = new b2WorldId();
    b2WorldDef def = b2DefaultWorldDef();
    def.gravity=gravity;
    *id = b2CreateWorld(&def);
    if (!b2World_IsValid(*id)){
        std::cerr << "World Creation failed\n";
        delete id;
        return;
    }
    ptr.reset(id, delW);
}
void ppWorld::sim(){
    if (ptr.get()){
        b2World_Step(get(), 1.0/60, 4);
    }
}
b2WorldId ppWorld::get(){
    return *ptr.get();
}