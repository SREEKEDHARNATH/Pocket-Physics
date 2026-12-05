#include "physics.hpp"
#include "app.hpp"
#include "box2d/box2d.h"
#include "box2d/collision.h"
#include "box2d/id.h"
#include "box2d/types.h"
#include <iostream>
void delW(b2WorldId* w){
    if (w){
        if (b2World_IsValid(*w)){
            b2DestroyWorld(*w);
        }
        delete w;
    }
}
void delB(b2BodyId* b){
    if (b){
        if (b2Body_IsValid(*b)){
            b2DestroyBody(*b);
        }
        delete b;
    }
}
ppWorld::ppWorld(vec gravity){
    b2WorldId* id = new b2WorldId();
    b2WorldDef def = b2DefaultWorldDef();
    gravity.x*=32;
    gravity.y*=32;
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

ppBody::ppBody(ppWorld& w,vec pos, vec d, b2BodyType type){
    b2BodyId* id = new b2BodyId();
    b2BodyDef def = b2DefaultBodyDef();
    def.position=pos;
    def.type=type;
    *id = b2CreateBody(w.get(), &def);
    if (!b2Body_IsValid(*id)){
        std::cerr << "Body Creation failed\n";
        delete id;
        return;
    }
    ptr.reset(id,delB);

    b2Polygon poly = b2MakeBox(d.x/64.0, d.y/64.0);
    b2ShapeDef shdef = b2DefaultShapeDef();
    shdef.density=1;
    shdef.isSensor=false;
    shdef.material.friction=1.0;
    shdef.material.restitution=0;
    b2ShapeId sh=b2CreatePolygonShape(*id, &shdef, &poly);
    if (!b2Shape_IsValid(sh)){
        std::cerr << "Shape Creation failed\n";
    }
}
vec ppBody::getPos(){
    if (ptr.get()){
        return b2Body_GetPosition(get());
    }
    return {-1,-1};
}
b2BodyId ppBody::get(){
    return *ptr.get();
}