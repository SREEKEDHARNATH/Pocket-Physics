#include "app.hpp"
#include "box2d/id.h"
#include <memory>
class ppWorld{
    std::shared_ptr<b2WorldId> ptr;
    public:
        ppWorld(vec gravity={0,10});
        void sim();
        b2WorldId get();
};