# AIS2203 – Car Simulator

Semester project for AIS2203. It's a car simulated in threepp, plus a separate client that gets the car's state over TCP.

The plan is to end up with a manual mode (drive with the keyboard) and an automatic mode, where a separate autopilot program follows a road and avoids obstacles.

## How it works

- **sim**: runs the physics (fixed 240 Hz timestep) and draws the car. A second thread handles the network and sends the car's state to whoever connects, 20 times a second.
- **client**: connects to the sim and prints what it gets.

The two threads only share data through a `Mailbox` (mutex inside), so the render loop never waits on the network. When you close the window, the network thread stops cleanly. A `stop_callback` closes the socket so `accept()` doesn't hang.

Messages are a 4-byte length followed by JSON, like:
```
{"heading":0.21,"speed":1.03,"x":-0.11,"z":-1.06}
```

## Building

I use CLion with the bundled MinGW. Add these CMake options:

```
-DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
-DVCPKG_TARGET_TRIPLET=x64-mingw-static
-DVCPKG_HOST_TRIPLET=x64-mingw-static
```

Then do Reset Cache and Reload Project. The first build takes ages because vcpkg builds OpenCV.

Dependencies: threepp and SimpleSocket (FetchContent), nlohmann-json and OpenCV (vcpkg).

## Running

1. Start `sim` (listens on port 9000)
2. Start `client` 

You can kill the client and start it again, and it reconnects.

## Lidar

The car has a simulated lidar: a fan of **61 rays**, 2° apart, from 60° right to
60° left of where the car is pointing. Every message to the client contains one
distance per ray. A ray that hits nothing reads the maximum range, 30 m.

### Why 2° between rays

Rays spread apart the further out they go. At 30 m, two neighbouring rays are
30 m · 2° (0.035 rad) = **1.05 m** apart, which is less than a barrel's width (1.2 m),
so a barrel can never slip between two rays. With 10° spacing, a barrel could stay
unseen until it was only 6.9 m away.

### How one ray measures a distance

A ray starts at the car and goes straight out in a direction `d`:

```
point at distance t along the ray = start + t · d
```

A barrel is a circle with a centre `c` and a radius `r`. The ray hits the barrel
where a point on the ray is exactly `r` away from the centre:

```
| start + t · d − c | = r
```

Squaring both sides gives a quadratic equation in `t`:

```
t² + 2·b·t + k = 0      with   b = (start − c) · d
                               k = |start − c|² − r²
```

- If `b² − k < 0` there is no solution: the ray **misses** the barrel.
- Otherwise there are two solutions: where the ray **enters** the circle and where
  it **leaves**. The smaller one, `t = −b − √(b² − k)`, is the distance to the
  barrel's surface, which is what the lidar reports.
- If `t < 0`, the barrel is behind the car and is ignored.

With several barrels, each ray reports the nearest one it hits. A little noise
(3 cm) is added, like a real lidar.

**Example:** a barrel 10 m straight ahead with radius 0.6 m reads 10 − 0.6 = **9.4 m**.

## Done
- Car moving
- Network thread + client
- Send commands back to the sim
- Road
- Lane sensor
- Autopilot program
- Obstacles
- Lidar camera
- Car collision
- Braking/avoiding

## To do
- Manual/automatic mode