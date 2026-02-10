#ifndef ROVERBASE_ARDUINO_WHEEL_HPP
#define ROVERBASE_ARDUINO_WHEEL_HPP

#include <string>
#include <cmath>


class StepperWheel
{
    public:

    std::string name = "";
    float enc = 0;
    double cmd = 0;
    double pos = 0;
    double vel = 0;
    double rads_per_count = 0;
    double gear_ratio = 14;

    StepperWheel() = default;

    StepperWheel(const std::string &wheel_name, int counts_per_rev)
    {
      setup(wheel_name, counts_per_rev);
    }

    
    void setup(const std::string &wheel_name, int counts_per_rev)
    {
      name = wheel_name;
      rads_per_count = (2*M_PI)/counts_per_rev;
    }

    double calc_enc_angle()
    {
      return enc * rads_per_count;
    }

    // convert vel from rad/s to steps/sec for stepper motor
    double calc_steps_per_sec(double vel){
      double steps_per_sec = vel * 254.647;  // required steps per sec for desired speed without gearbox

      steps_per_sec = steps_per_sec * gear_ratio;  // required steps per sec for desired speed with gearbox

      return steps_per_sec;
    }

};


#endif // ROVERBASE_ARDUINO_WHEEL_HPP
