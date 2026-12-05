## Scene
The scene is the root object. It holds a single b2World reference, and an array of unique pointers to generic objects. It's the central hub of our bookkeeping

Inside box2d, b2World owns b2Body. My C++ objects (Player, Wall) live inside scenes.

Why a pointer vector and not just a vector? A vector relocates its elements. The pointer list only keeps the references, and thus the objects stay put at fixed heap addresses.

## Body Lifetime = Object LifeTime (RAII)

BaseObject needs to have, in its destructor, the method that destroys the mode. 

```cpp

m_body->GetWorld()->DestroyBody(m_body);

```

And thus, the world must outlive every entity. And remember, Box2D forbids body destruction during world.Step().

## Scene update


SetTargetFPS is a request. When a frame takes longer, real time advances more than the fixed delta time and the game seems to run slower. To fix that we need an accumulator that calculates the actual time spent in the frame.


## The body object bridge:

```cpp
m_body->SetUserData(this);

```

We can attach a piece of data to the b2Body, and we attach itself to it. Why? So we can get it's pointer through:

```cpp
auto* obj = static_cast<BaseObject*>(body->GetuserData().pointer);
```

This way this is non-owning, which means we don't copy and have two instances of the object, but rather have a single pointer.
