#pragma once
#include "base_object/BaseObject.h"

class Wall : public BaseObject {
    public: 
        Wall(b2World& world);
        void Draw() override;

    private:
};
