# Active

> Current version: v0.0.0

## Workstream: Combat

We just finished platform despawns and all else. Now we go to implementing combat.

## Currently

Nothing started just yet.
;Planning how to implement combat:

1. Create an enemy class with a health counter.
2. Organize player actions into discrete functions and add an attack action
3. Hitboxes and hurtboxes 
4. Player damage to enemy
5. Enemy damage to player
6. Enemy movement - ground
7. Flying enemies

After that we will urgently need sprites or some art.

## Hitbox architecture planning

box2d has a callback system for AABB queries, and this makes things a little bit complicated because logic will have to be separated.

The idea is:
In FrameUpdate I gather user input and request the query.
PhysicsUpdate runs, and I believe that all callbacks will be called during world step, so I accumulate all callback results into one vector
In PostPhysics I actually apply all the damage and  already apply impulse to the affected entities so their velocity is updated next frame.

## Extra notes
:
Some cool things I learned reading code:

Using structs for input each frame
Using structs for game state each frame and comparing current frame with previous frame so get events (useful for sfx)
Using ternary operators for timers:
timer_time = timer_time > 0.0f : timer_time-delta ? 0.0f 




