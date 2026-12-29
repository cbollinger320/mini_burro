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

This is a table showing calculated values between 100:1 and 75:1 motors using pololu's documentation, next to my experimental results. My experimental results have a 1.25% error with the 75:1 gear ratio model of the polulu Zumo32U4. Given that I found this robot in the Drexel IEEE storage closet in an unsealed box for the 100:1 model, it is very likely that it was mixed up with the 75:1 model when put away. I will be moving forward with 75:1 gear ratio moving forward.