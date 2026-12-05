#pragma once
#include "base_object/BaseObject.h"

class Wall : public BaseObject {
    public: 
        Wall(b2World& world, b2Vec2 halfSize, b2Vec2 position);
        void Draw() override;

    private:
        
};
