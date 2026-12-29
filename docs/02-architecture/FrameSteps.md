Each frame is one rendered frame to the screen.

It all happens in the following order:

**Scene::Update()** is called, and this update function is the parent function to all frame logic.

In order, what should be called:


**BaseObject::FrameUpdate:**
Logic for each object class


**BaseObject::PhysicsUpdate:**
Run Box2D physics step according to the physics accumulator.


**BaseObject::PostPhysics:**
Runs after physics and is useful for visual adjustments and logic that takes the updated physics into account. If something references any physics variable in the Update function to update something else, it will be **One frame delayed**. Using post-physics properly is the correct way to make the game feel frame-perfect.

**Scene::Draw():** 
The last function to be called in the most abstract scope, which is main.cpp's raylib while loop. 
