# Processing raw Zumo sensor data

12/24/2026

I chose one ROS 2 processing node to share configuration and limit the number of processes running on the Raspberry Pi. Each sensor subscription triggers its own callback when a message arrives. This avoids polling idle topics. Callbacks still need to finish quickly because messages can queue up.

## Encoder ticks to distance

[Pololu's Zumo guide](https://www.pololu.com/docs/0J63/all#3.3) gives 12 counts per motor shaft revolution. With the 100.37:1 gearbox, each drive sprocket revolution corresponds to `100.37 × 12 = 1204.44` counts (CPR).

Using the 39 mm tread height as an initial estimate of effective diameter, the conversion factor is `k = π × 0.039 / 1204.44 ≈ 0.000101725 m/tick`. For each track, `distance = change in ticks × k`. I'll calibrate this estimate against measured travel.

## Constructor and state

- **Configuration** — Compute `k` once. Keep the effective track separation `b` in meters and a configurable maximum sample gap of 200 ms. Reject nonpositive or nonfinite configuration values at startup.
- **Persistent state** — Initialize pose `(x, y, θ)` to `(0, 0, 0)` and the previous encoder measurement to `None`. Each saved measurement contains the Zumo timestamp in microseconds and both cumulative tick counts.
- **Local variables** — The current sample, elapsed time, tick differences, track distances, forward displacement, heading change and velocities are needed only during one update.

## Encoder callback and output

The callback reads `zumo_us`, `left` and `right` directly from the `EncoderTicks` message on `/zumo/encoder_ticks`. The serial bridge has already parsed the packet.

For a valid interval, use the Zumo timestamps to calculate elapsed seconds. Compute forward travel as `Δs = (dR + dL) / 2` and heading change as `Δθ = (dR - dL) / b`. Divide each by elapsed seconds to get forward velocity and yaw rate.

**Proposed midpoint integration** — During a gradual turn, approximate the direction of travel with `θ_mid = θ_old + Δθ / 2`. Add `Δs × cos(θ_mid)` to x and `Δs × sin(θ_mid)` to y. Store `θ_old + Δθ` as the final heading. Save the current measurement as the next baseline.

Publish `nav_msgs/msg/Odometry` on `/wheel/odom` with a ROS timestamp, pose in `odom`, velocity in `base_link`, and pose and twist covariances. This lets me compare the wheel-only trajectory with the EKF estimate. Covariance values still need calibration.

## Edge cases

- **First sample** — Save the actual counts and timestamp as the baseline. Skip integration and publication until a second valid sample arrives.
- **Unchanged counts** — Publish zero velocity and unchanged pose for a valid time interval.
- **Reverse motion and turns** — Negative tick differences indicate reverse track motion. Equal and opposite track distances give a turn in place. Unequal magnitudes also produce translation.
- **Timestamp rollover** — Compute `Δt_us = (new_us - old_us) mod 2^32`. Discard duplicate timestamps without changing the baseline.
- **Encoder rollover** — For wrapping 32-bit counters, use the signed difference `((new - old + 2^31) mod 2^32) - 2^31`. This assumes less than half the counter range of movement between samples. Firmware must also define its overflow behavior.
- **Missing messages** — Wait for the next sample. Use the actual elapsed interval for short gaps. If the sample gap exceeds 200 ms or a restart is detected, warn, preserve pose and use the new sample as the baseline. Skip the uncertain interval. A callback alone can detect a gap only when messages resume.
- **Implausible displacement** — Check each track against a measured speed limit and elapsed time before integrating. Reject and flag impossible jumps. The speed limit and restart detection criteria remain open.

## Acceleration counts to m/s²

To be documented.
