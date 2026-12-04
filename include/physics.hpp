#include "app.hpp"
#include "box2d/id.h"
#include "box2d/types.h"
#include <memory>
class ppWorld{
    std::shared_ptr<b2WorldId> ptr;
    public:
        ppWorld(vec gravity={0,10});
        void sim();
        b2WorldId get();
};
class ppBody{
    std::shared_ptr<b2BodyId> ptr;
    public:
        ppBody(ppWorld& w,int x,int y,vec d, b2BodyType type);
        vec getPos();
        b2BodyId get();
};