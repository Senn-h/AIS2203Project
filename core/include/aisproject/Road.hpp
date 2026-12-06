#pragma once
#include <vector>

namespace aisproject {

    struct Point2 { double x = 0, z = 0; };

    struct Pose2 { double x = 0, z = 0, heading = 0; }; // pos + dir

    struct RoadError {
        double crossTrack = 0;   // [m] how far car is off centerline
        double headingErr = 0;   // [rad] how far car is off from the road facing dir
        double station = 0;      // [m] how far along the road this spot is, from point 0
    };

    class Road {
    public:
        explicit Road(std::vector<Point2> centreline, double width);

        // Random closed loop
        static Road procedural(unsigned seed, double radius = 30.0, double width = 4.0, int points = 400,
                          double wiggle = 0.3, int maxBumps = 4);

        // A pose on the centreline at point 0
        Pose2 start() const;

        // How far off at this point
        RoadError errorAt(double x, double z, double heading) const;

        const std::vector<Point2>& centreline() const { return pts_; }
        double width() const { return width_; }
        double length() const { return cumulative_.back(); }   // [m] once around

    private:
        std::vector<Point2> pts_;          // closed loop
        double width_;
        std::vector<double> cumulative_;   // [m] distance along the road to each point
    };

}