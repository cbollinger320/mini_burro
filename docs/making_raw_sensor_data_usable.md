12/24/2026

Encoder ticks -> distance:
In order to calculate distance from the motor encoders, we must conver encoder ticks into meters. Pololu has documentation on this at https://www.pololu.com/docs/0j63/all#3.3. My model has 100:1 gearbox and the encoders provide a resolution of 12 counts per revolution of the motor shaft. We need to determine the number of encoder counts per revolution of the wheel in order to get the distance traveled. Pololu states that to get the counts per revolution, we simply need to multiply the gearbox ratio by 12. 

100.37 * 12 = 1204.44 CPR
(100.37:1 is the precise gear ratio)

Now that we have encoder counts per revolution we can plug it into the general formula: **Distance = wheel revolutions * pi * diameter of wheel**. We can substitute wheel rotations with Encoder ticks / CPR. The Zumo has 39mm wheels when including the track, so the equation will look like this:

**d = (enc / CPR) * pi * 39**

Acceleration integers -> m/s^2:


