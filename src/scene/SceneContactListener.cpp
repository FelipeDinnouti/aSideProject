#include "scene/SceneContactListener.h"
#include "base_object/BaseObject.h"
#include "player/Player.h"

#include "scene/Scene.h"

SceneContactListener::SceneContactListener(Scene* scene) 
{
    m_scene = scene;
}

void SceneContactListener::BeginContact(b2Contact* contact) {
    BaseObject* object_a = m_scene->GetObjectFromFixture(contact->GetFixtureA()); 
    BaseObject* object_b = m_scene->GetObjectFromFixture(contact->GetFixtureB());

    if (!object_a || !object_b) { return; }

    if (object_a->GetType() == ObjectType::Player) {
        Player* player = static_cast<Player*>(object_a);
        player->Collided(object_b); // How do I correctly access the Players functions? Currently this is a BaseObject and thus does not have the method that only the player has.
    } else if (object_b->GetType() == ObjectType::Player) {
        Player* player = static_cast<Player*>(object_b);
        player->Collided(object_a);
    }
}
