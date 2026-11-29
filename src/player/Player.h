#pragma once
#include <box2d/box2d.h>
#include "base_object/BaseObject.h"

class Player : public BaseObject {
    public:
        explicit Player(b2World& world);
        void Update() override;
        void Draw() override;
    
    private:
        int m_health = 5;
};
