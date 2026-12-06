#pragma once
#include "threepp/input/KeyListener.hpp"
#include "aisproject/Messages.hpp"
#include <iostream>

enum class Mode { Manual, Automatic };

class KeyInput : public threepp::KeyListener {
public:
    // called once when a key goes down
    void onKeyPressed(threepp::KeyEvent evt) override {
        if (evt.key == threepp::Key::M) {
            mode_ = (mode_ == Mode::Manual) ? Mode::Automatic : Mode::Manual;
            std::cout << "[sim] mode: " << (mode_ == Mode::Manual ? "MANUAL" : "AUTOMATIC") << "\n";
        }
        setArrow(evt.key, true);
    }

    void onKeyReleased(threepp::KeyEvent evt) override { setArrow(evt.key, false); }

    Mode mode() const { return mode_; }

    // The command the arrow keys ask for right now.
    aisproject::Command manualCommand() const {
        aisproject::Command c;
        if (up_)         c.throttle = 3.0;     // accelerate
        else if (down_)  c.throttle = -4.0;    // brake
        else             c.throttle = -0.5;    // no key roll out slowly
        if (left_)  c.steering += 0.25;
        if (right_) c.steering -= 0.25;
        return c;
    }

private:
    // Arrow keys are held: remember whether each one is down right now.
    void setArrow(threepp::Key key, bool down) {
        using threepp::Key;
        if (key == Key::W)    up_ = down;
        if (key == Key::S)  down_ = down;
        if (key == Key::A)  left_ = down;
        if (key == Key::D) right_ = down;
    }

    bool up_ = false, down_ = false, left_ = false, right_ = false;
    Mode mode_ = Mode::Automatic;              // start driving itself
};