#include "Wall.h"

Wall::Wall(b2World& t_world, b2Vec2 t_halfSize, b2Vec2 t_position) : BaseObject(t_world, Desc{
            .position{t_position},
            .halfSize{t_halfSize},
            .type = b2_staticBody
        })
{

}

void Wall::Draw() {
    BaseObject::Draw();
}
