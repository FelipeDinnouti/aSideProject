## Platforms

The platforms are just Walls instantiated randomly. However, it is interesting to have them load/unload according to the distance from the camera. And unloading loading means we destroy/create objects according to their distance. 

So firstly I need to think how this algorithm would work. We need two rules:

1. Platforms that are at a certain distance threshold get destroyed. 
2. Platforms are created at an offset from a certain landmark point. The landmarks are defined in predictable locations (e.g. multiples of 5m) and the platforms are placed relative to those landmarks. Once a landmark is within range, it creates. 

Knowing which landmarks are in range is the interesting challenge: I only need to load ones that weren't yet loaded.

First idea:

Maintain a counter of rendered landmarks. Given the size threshold, there must always be n landmarks rendered at all times. Ah, I know.

We preload all landmarks around the player at spawn. There will be n landmarks loaded.
There will always be b landmarks loaded.
If the player is going right, once the left-most landmark exits range, the right-most landmark will have entered. So every time we unload one we load another, and thus, exactly n landmarks are loaded at any given time.

And then every frame we just check one thing twice: distance from the next left landmark and distance from the next right landmark.


And this has a nice abstraction: We quantize the player position in the distance between each landmark.

So if distance is like 10, and players position is 14.4, the quantized position is 1. 
Once the quantized position changes, we unload and load a new platform.


