#include <iostream>

#include "wall/Wall.h"
#include "base_object/BaseObject.h"  

Wall::Wall(Scene& t_scene, b2Vec2 t_halfSize, b2Vec2 t_position) : BaseObject(t_scene, Desc{
            .position{t_position},
            .halfSize{t_halfSize},
            .type = b2_staticBody
        })
{
    m_object_type = ObjectType::Wall; 
    // std::cout << "Wall Instantiated" << std::endl;  
}

void Wall::Draw() {
    BaseObject::Draw();
}
