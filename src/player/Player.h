#pragma once
#include <box2d/box2d.h>
#include "base_object/BaseObject.h"

class Player : public BaseObject {
    public:
        Player(b2World& world);
        void Draw() override;
    
    private:
        int health;
};
