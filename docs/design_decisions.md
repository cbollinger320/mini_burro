12/23/2026
Various design decisions have been made thus far to the mini-burro project. For 

12/29/2026
After doing initial displacement calibration, it seems like my assumptions that I was using a Zumo32U4 with 100:1 motors is incorrect. 

| Parameter                    | 100:1 motors | 75:1 motors | Experimental    |
|------------------------------|-------------:|------------:|----------------:|
| Gear ratio                   | 100.37       | 75.81       | 76.77 inferred  |
| Counts per output revolution | 1,204.44     | 909.72      | 921.28 inferred |
| mm per tick                  | 0.10173      | 0.13468     | 0.13299         |
| Expected ticks per meter     | 9,830        | 7,425       | 7,519           |

I found this robot in the Drexel IEEE storage closet in an unsealed 100:1 box. The measured distance per tick was about 1.25% below the 75.81:1 model prediction. I chose 75.81 as a working assumption with a 39 mm effective diameter. Confirming the actual gearbox requires a separate check, such as counting encoder ticks per full drive sprocket revolution.

### Motor trim

[Experiment 4](initial_displacement_calibrations) showed a pooled 2.73% excess in right encoder ticks during forward travel. The bridge scales the right command by 0.97345 after validating the original request. Applying trim once in `Control.request()` keeps scheduling independent of power correction. The encoder data stays unchanged. The run-to-run variation warrants a comparison drive before relying on this trim.
