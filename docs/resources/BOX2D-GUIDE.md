# Box2D: Physics Simulation and Raylib Integration

> How Box2D simulates a physical world, and how to make Raylib draw it.

## Overview

Box2D is a 2D rigid body physics engine. It simulates gravity, collisions,
joints, and forces on geometric shapes. You don't animate objects directly —
you apply forces and let the solver figure out where things end up.

The integration pattern with Raylib is straightforward: each frame, you tell
Box2D to **step** (advance the simulation by one time step), then you ask
Box2D for the **positions and rotations** of your bodies, and you draw them
at those positions. Box2D doesn't draw anything. Raylib doesn't simulate
anything. They meet in the middle.

## The Model

| Part | Role |
|------|------|
| `b2World` | The simulation container. Owns all bodies and handles stepping. |
| `b2Body` | A rigid body — has position, rotation, velocity, and mass. |
| `b2Shape` | Geometry attached to a body (circle, polygon, edge). |
| `b2Fixture` | Binds a shape to a body with material properties (friction, density). |
| `b2Contact` | A collision event between two fixtures. Created and destroyed automatically. |
| `b2Joint` | A constraint between two bodies (revolute, prismatic, distance, etc.). |
| Time step | How far the simulation advances per call. Must be fixed and consistent. |

### The Relationship

```
b2World
  └── b2Body (dynamic)
        ├── b2Fixture → b2Shape (circle)
        ├── b2Fixture → b2Shape (polygon)
        └── velocity, mass, damping
  └── b2Body (static)
        └── b2Fixture → b2Shape (polygon)
```

A world contains bodies. Bodies have fixtures. Fixtures have shapes. This is
the only hierarchy that matters.

## Phase 1: Setting Up Box2D

### Creating the World

```cpp
b2Vec2 gravity(0.0f, -9.8f);  // downward gravity
b2World world(gravity);
```

Gravity is a vector. `(0, -9.8)` is standard Earth gravity (Y-up convention).
If your coordinate system has Y-down (like screen space), use `(0, 9.8)` or
negate positions when drawing.

### Body Definitions

Before creating a body, you define its properties:

```cpp
b2BodyDef bodyDef;
bodyDef.type = b2_dynamicBody;     // moves under simulation
bodyDef.position.Set(10.0f, 5.0f); // initial position in meters
```

Body types:

| Type | Behavior |
|------|----------|
| `b2_staticBody` | Doesn't move. Infinite mass. Used for walls, floors. |
| `b2_dynamicBody` | Moves under forces and collisions. Has mass and inertia. |
| `b2_kinematicBody` | Moves via velocity only. Not affected by forces or collisions. |

### Creating Bodies

```cpp
b2Body* body = world.CreateBody(&bodyDef);
```

The world owns the body. Do not `new` or `delete` bodies. The world manages
their lifetime.

### Adding Shapes (Fixtures)

Shapes are attached to bodies via fixtures:

```cpp
b2PolygonShape box;
box.SetAsBox(1.0f, 1.0f);  // half-width, half-height in meters

b2FixtureDef fixtureDef;
fixtureDef.shape = &box;
fixtureDef.density = 1.0f;    // mass per area (kg/m²)
fixtureDef.friction = 0.3f;   // surface friction (0–1)
fixtureDef.restitution = 0.5f; // bounciness (0 = no bounce, 1 = perfect)

body->CreateFixture(&fixtureDef);
```

**Half-extents, not full-extents.** `SetAsBox(1, 1)` creates a 2×2 meter box,
not a 1×1 box. This is the most common Box2D mistake.

Density determines mass. A fixture with density 0 is treated as static.
Mass is calculated automatically from density and shape area.

## Phase 2: The Game Loop

This is the critical integration point. The loop has two phases:

1. **Input** — read user input, apply forces/velocities to bodies.
2. **Step** — advance the simulation, read back positions.

```cpp
while (!WindowShouldClose()) {
    // --- INPUT PHASE ---
    if (IsKeyDown(KEY_SPACE)) {
        body->ApplyForceToCenter(b2Vec2(0, 10), true);
    }

    // --- PHYSICS PHASE ---
    float timeStep = 1.0f / 60.0f;  // fixed at 60 Hz
    int velocityIterations = 8;
    int positionIterations = 3;
    world.Step(timeStep, velocityIterations, positionIterations);

    // --- RENDER PHASE ---
    BeginDrawing();
        ClearBackground(RAYWHITE);
        // ... draw everything using body positions ...
    EndDrawing();
}
```

### Why Fixed Time Step

Box2D expects a **constant** time step. If you pass different values each
frame (e.g., the actual delta time), the simulation becomes unstable —
objects jitter, tunnel through walls, or explode.

The fix: decouple physics time from render time.

```cpp
const float fixedDt = 1.0f / 60.0f;
float accumulator = 0.0f;

// In the game loop:
accumulator += GetFrameTime();
while (accumulator >= fixedDt) {
    world.Step(fixedDt, 8, 3);
    accumulator -= fixedDt;
}
```

This runs the simulation in fixed increments regardless of frame rate.
If the frame takes longer, more steps run. If it's fast, fewer.
The render then interpolates between the last two states for smooth display.

### Iteration Counts

- **Velocity iterations** (default 8): how many times the solver refines
  velocities. Higher = more accurate but slower.
- **Position iterations** (default 3): how many times the solver corrects
  positions to resolve overlap. Higher = fewer objects sinking into each other.

For most 2D games, 8 and 3 are fine. Increase if you have fast-moving objects
or stacks of bodies.

## Phase 3: Reading Body State

After stepping, query bodies for their current state:

```cpp
b2Vec2 position = body->GetPosition();
float angle = body->GetAngle();  // radians
```

To draw:

```cpp
DrawTexturePro(texture,
    sourceRect,
    (Rectangle){
        position.x * SCALE - halfWidth,  // convert meters to pixels
        (SCREEN_HEIGHT - position.y * SCALE) - halfHeight,  // flip Y
        width,
        height
    },
    origin,
    -angle * (180.0f / PI),  // convert radians to degrees, negate for screen Y
    WHITE);
```

### Coordinate Conversion

Box2D works in **meters**. Raylib works in **pixels**. You need a scale factor:

```cpp
const float SCALE = 30.0f;  // 1 meter = 30 pixels
```

Common choice: 30–50 pixels per meter. Too small and objects look tiny. Too
large and collisions feel floaty.

Also: Box2D uses **Y-up**. Raylib uses **Y-down**. When drawing, flip Y:

```
screenY = screenHeight - (worldY * SCALE)
```

The negation of the angle when drawing handles the rotation direction flip.

## Phase 4: Debug Drawing

Box2D doesn't draw, but you can ask it for shape outlines:

```cpp
// For each body in the world:
for (b2Body* b = world.GetBodyList(); b; b = b->GetNext()) {
    for (b2Fixture* f = b->GetFixtureList(); f; f = f->GetNext()) {
        b2Shape::Type type = f->GetType();
        if (type == b2Shape::e_circle) {
            b2CircleShape* circle = (b2CircleShape*)f->GetShape();
            b2Vec2 center = b->GetWorldPoint(circle->m_p);
            DrawCircleLines(
                center.x * SCALE,
                screenHeight - center.y * SCALE,
                circle->m_radius * SCALE,
                GREEN
            );
        } else if (type == b2Shape::e_polygon) {
            b2PolygonShape* poly = (b2PolygonShape*)f->GetShape();
            for (int i = 0; i < poly->m_count; i++) {
                b2Vec2 v1 = b->GetWorldPoint(poly->m_vertices[i]);
                b2Vec2 v2 = b->GetWorldPoint(poly->m_vertices[(i + 1) % poly->m_count]);
                DrawLine(
                    v1.x * SCALE, screenHeight - v1.y * SCALE,
                    v2.x * SCALE, screenHeight - v2.y * SCALE,
                    GREEN
                );
            }
        }
    }
}
```

This gives you green wireframe outlines of every collision shape. Indispensable
for debugging.

### Hitboxes vs. Visuals

A common pattern: the Box2D body is simpler than the visual sprite. The
collision shape is a circle or rectangle, but the sprite has irregular edges.
The visual sprite is drawn using the body's position and rotation, but the
collision shape is invisible (or debug-drawn in green). This separation of
physics and rendering is intentional — keep it.

## Phase 5: Forces, Impulses, and Velities

Three ways to move a body:

| Method | When to use |
|--------|-------------|
| `SetLinearVelocity()` | Direct control (platformer movement, telekinesis). |
| `ApplyLinearImpulse()` | Instantaneous force (jumping, shooting). |
| `ApplyForceToCenter()` | Continuous force (thrust, wind, gravity well). |

**Velocity** replaces the current velocity. Good for character controllers
where you want exact control:

```cpp
body->SetLinearVelocity(b2Vec2(moveX, body->GetLinearVelocity().y));
```

**Impulse** adds velocity for one frame. Good for jumps:

```cpp
body->ApplyLinearImpulse(b2Vec2(0, jumpForce), body->GetWorldCenter(), true);
```

**Force** pushes over time. Good for continuous effects:

```cpp
body->ApplyForceToCenter(b2Vec2(thrust, 0), true);
```

The `true` parameter wakes the body (activates simulation if it was sleeping).

## Phase 6: Joints

Joints constrain bodies relative to each other.

| Joint | Use case |
|-------|----------|
| `b2RevoluteJoint` | Hinge — two bodies share a pivot point. Pendulums, doors, ragdolls. |
| `b2PrismaticJoint` | Slider — two bodies move along a single axis. Elevators, pistons. |
| `b2DistanceJoint` | Spring — two bodies maintain a distance. Ropes, elastic bands. |
| `b2WeldJoint` | Rigid — two bodies fixed together. Temporary fusing. |
| `b2FrictionJoint` | Limits relative motion. Surface contact, dragging. |

Creating a revolute joint:

```cpp
b2RevoluteJointDef jointDef;
jointDef.bodyA = bodyA;
jointDef.bodyB = bodyB;
jointDef.localAnchorA = bodyA->GetLocalCenter();
jointDef.localAnchorB = bodyB->GetLocalCenter();
jointDef.enableLimit = true;
jointDef.lowerAngle = -0.5f;  // radians
jointDef.upperAngle = 0.5f;

b2RevoluteJoint* joint = (b2RevoluteJoint*)world.CreateJoint(&jointDef);
```

Joints are created through the world, not through bodies. The world owns them.

## Phase 7: Contact Events

Box2D detects collisions automatically. To react to them, implement a
contact listener:

```cpp
class GameContactListener : public b2ContactListener {
    void BeginContact(b2Contact* contact) override {
        b2Fixture* fixtureA = contact->GetFixtureA();
        b2Fixture* fixtureB = contact->GetFixtureB();
        // React to collision: damage, sound, particle spawn, etc.
    }

    void EndContact(b2Contact* contact) override {
        // Contact ended
    }
};

GameContactListener listener;
world.SetContactListener(&listener);
```

The contact listener fires **during** `world.Step()`. Do not modify the
world (create/destroy bodies) inside contact callbacks — queue events and
process them after the step.

### User Data

To identify what collided, attach user data to bodies or fixtures:

```cpp
body->SetUserData((void*)entityId);

// In contact handler:
int idA = (int)contact->GetFixtureA()->GetBody()->GetUserData();
```

This avoids dynamic casts and keeps the handler fast. Use an integer ID
or a pointer to your game object.

## Common Mistakes

- **Mistake**: Simulation is unstable, objects jitter or fly off.
  **Why it happens**: Passing variable time steps to `world.Step()`.
  **Fix**: Use a fixed time step (1/60 or 1/50). Accumulate real time and
  step in fixed increments.

- **Mistake**: Box2D units don't match screen pixels.
  **Why it happens**: Using pixel coordinates directly in Box2D.
  **Fix**: Box2D expects meters. Multiply by a scale factor (30–50 px/m)
  when converting to screen coordinates for drawing.

- **Mistake**: Objects pass through each other at high speed.
  **Why it happens**: The object moves more than its size per time step.
  **Fix**: Increase velocity/position iterations, or use CCD (continuous
  collision detection) on fast bodies via `b2BodyDef::bullet = true`.

- **Mistake**: Bodies don't respond to forces.
  **Why it happens**: Body is static, or density is 0.
  **Fix**: Ensure `bodyDef.type = b2_dynamicBody` and fixture density > 0.

- **Mistake**: Segfault or crash when accessing body after destroy.
  **Why it happens**: Body was destroyed but pointer still used.
  **Fix**: Nullify your pointer after `world.DestroyBody(body)`. Never
  store raw body pointers long-term if bodies can be destroyed.

- **Mistake**: Joints cause explosions.
  **Why it happens**: Joint limits or motor speeds are too aggressive for
  the time step.
  **Fix**: Reduce motor speeds, loosen limits, or increase solver iterations.

## See Also

- `[Raylib Guide](RAYLIB-GUIDE.md)` — drawing, textures, cameras, and shaders.
- `[CMake Guide](CMAKE-GUIDE.md)` — adding Box2D to the build system.
