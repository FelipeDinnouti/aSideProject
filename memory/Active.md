# Active

> Current version: v0.0.0

## Workstream: Procedural platforms

I have already implemented a good scene object and the BaseObject classes is slowly but surely taking good shape.
The next thing now is making it feel more like a game with procedural platforms and a lerping camera.
Camera has been implemented. Next thing are the procedural platforms.
After that we already have combat!

## Currently

Just implemented an inverse lerp camera which turned out to be very interesting. Physics and movement still does not quite fit my taste but that will be tuned as the project continues. And throwing random values does NOT work so I will have to sit down and do some math.
Platforms spawn infinitely but still do not despawn. As soon as despawning is implemented I need to:
1. Do some general cleanup on the code
2. Implement spawn constraints (so they aren't too close to each other)

After that we close procedural platforms and move on to polishing controls, implementing simple combat with one dummy. 
I can already start drawing pixelart and figuring that out which would be interesting.


## Extra notes
:
Some cool things I learned reading code:

Using structs for input each frame
Using structs for game state each frame and comparing current frame with previous frame so get events (useful for sfx)
Using ternary operators for timers:
timer_time = timer_time > 0.0f : timer_time-delta ? 0.0f 




