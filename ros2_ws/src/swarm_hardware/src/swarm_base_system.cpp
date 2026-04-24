#include "swarm_hardware/swarm_base_system.hpp"
#include "hardware_interface/types/hardware_interface_type_values.hpp"

namespace swarm_base
{
    hardware_interface::CallbackReturn SwarmBaseHardware::on_init(
        const hardware_interface::HardwareInfo &info)
    {
        // // Create a ROS node
        // hardware_node_ = std::make_shared<rclcpp::Node>("swarm_base_hardware");

        // encoder_readings_sub_ = hardware_node_->create_subscription<std_msgs::msg::Float32MultiArray>(
        //     "/wheel_encoders", 10,
        //     [this](const std_msgs::msg::Float32MultiArray::SharedPtr msg)
        //     {
        //         encoder_readings_ = msg;
        //         // RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "encoder data updated");

        //     });   //subscription callback(lamda function)

        // wheel_vel_pub_ = hardware_node_->create_publisher<std_msgs::msg::UInt16MultiArray>("/wheel_velocity", 10);

        // Read namespace from URDF hardware parameters
        std::string robot_namespace = "";
        if (info.hardware_parameters.count("robot_namespace")) {
            robot_namespace = info.hardware_parameters.at("robot_namespace");
        }

        // Node options with namespace
        rclcpp::NodeOptions options;
        options.arguments({"--ros-args", "-r", "__ns:=/" + robot_namespace});

        hardware_node_ = std::make_shared<rclcpp::Node>("swarm_base_hardware", options);

        // Relative topic names — automatically namespaced
        encoder_readings_sub_ = hardware_node_->create_subscription<std_msgs::msg::Float32MultiArray>(
            "wheel_encoders", 10,    // ← removed leading /
            [this](const std_msgs::msg::Float32MultiArray::SharedPtr msg)
            {
                encoder_readings_ = msg;
            });

        wheel_vel_pub_ = hardware_node_->create_publisher<std_msgs::msg::UInt16MultiArray>(
            "wheel_velocity", 10);   // ← removed leading /

        if (hardware_interface::SystemInterface::on_init(info) !=
            hardware_interface::CallbackReturn::SUCCESS)
        {
            return hardware_interface::CallbackReturn::ERROR;
        } 
        
        info_ = info;
        size_t n = info_.joints.size();

        cfg_.left_wheel_name.resize(n/2);
        cfg_.right_wheel_name.resize(n/2);

        for(size_t i=0; i < n/2; ++i){
            cfg_.left_wheel_name[i] = info_.joints[i].name;
        }
        for(size_t i=0; i < n/2; ++i){
            cfg_.right_wheel_name[i] = info_.joints[i + n/2].name;
        }
        cfg_.enc_counts_per_rev_l = std::stoi(info_.hardware_parameters["enc_counts_per_rev_l"]);
        cfg_.enc_counts_per_rev_r = std::stoi(info_.hardware_parameters["enc_counts_per_rev_r"]);
        cfg_.wheel_separation = std::stof(info_.hardware_parameters["wheel_separation"]);

        wheel_l_.resize(n/2);
        wheel_r_.resize(n/2);

        for (size_t i = 0; i < n/2; ++i)
        {
            wheel_l_[i].setup(cfg_.left_wheel_name[i], cfg_.enc_counts_per_rev_l);
        }

        for (size_t i = 0; i < n/2; ++i)
        {
            wheel_r_[i].setup(cfg_.right_wheel_name[i], cfg_.enc_counts_per_rev_r);
        }

        for (const hardware_interface::ComponentInfo &joint : info_.joints)
        {
            // swarm_base has exactly 2 states and 1 commands interface on each joint
            if (joint.command_interfaces.size() != 1)
            {
                RCLCPP_FATAL(rclcpp::get_logger("SwarmBaseHardware"),
                             "Joint '%s' has %zu command interfaces found. 1 expected.", joint.name.c_str(),
                             joint.command_interfaces.size());
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.command_interfaces[0].name != hardware_interface::HW_IF_VELOCITY)
            {
                RCLCPP_FATAL(rclcpp::get_logger("SwarmBaseHardware"),
                             "Joint '%s' have %s command interfaces found. '%s' expected.", joint.name.c_str(),
                             joint.command_interfaces[0].name.c_str(), hardware_interface::HW_IF_VELOCITY);
                return hardware_interface::CallbackReturn::ERROR;
            }
            if (joint.state_interfaces.size() != 2)
            {
                RCLCPP_FATAL(
                    rclcpp::get_logger("SwarmBaseHardware"),
                    "Joint '%s' has %zu state interface. 2 expected.", joint.name.c_str(),
                    joint.state_interfaces.size());
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.state_interfaces[0].name != hardware_interface::HW_IF_POSITION)
            {
                RCLCPP_FATAL(
                    rclcpp::get_logger("SwarmBaseHardware"),
                    "Joint '%s' have '%s' as first state interface. '%s' expected.", joint.name.c_str(),
                    joint.state_interfaces[0].name.c_str(), hardware_interface::HW_IF_POSITION);
                return hardware_interface::CallbackReturn::ERROR;
            }

            if (joint.state_interfaces[1].name != hardware_interface::HW_IF_VELOCITY)
            {
                RCLCPP_FATAL(
                    rclcpp::get_logger("SwarmBaseHardware"),
                    "Joint '%s' have '%s' as second state interface. '%s' expected.", joint.name.c_str(),
                    joint.state_interfaces[1].name.c_str(), hardware_interface::HW_IF_VELOCITY);
                return hardware_interface::CallbackReturn::ERROR;
            }
        }

        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"),
                    "on init successful");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    std::vector<hardware_interface::StateInterface> SwarmBaseHardware::export_state_interfaces()
    {
        std::vector<hardware_interface::StateInterface> state_interfaces;

        size_t n = info_.joints.size();

        for(size_t i = 0; i < n/2; ++i)
        {
            state_interfaces.emplace_back(hardware_interface::StateInterface(
                wheel_l_[i].name, hardware_interface::HW_IF_POSITION, &wheel_l_[i].pos));
            state_interfaces.emplace_back(hardware_interface::StateInterface(
                wheel_l_[i].name, hardware_interface::HW_IF_VELOCITY, &wheel_l_[i].vel));
        }

        for(size_t i = 0; i < n/2; ++i)
        {
            state_interfaces.emplace_back(hardware_interface::StateInterface(
                wheel_r_[i].name, hardware_interface::HW_IF_POSITION, &wheel_r_[i].pos));
            state_interfaces.emplace_back(hardware_interface::StateInterface(
                wheel_r_[i].name, hardware_interface::HW_IF_VELOCITY, &wheel_r_[i].vel));
        }

        return state_interfaces;
    }

    std::vector<hardware_interface::CommandInterface> SwarmBaseHardware::export_command_interfaces()
    {
        std::vector<hardware_interface::CommandInterface> command_interfaces;

        size_t n = info_.joints.size();

        for(size_t i = 0; i < n/2; ++i)
        {
            command_interfaces.emplace_back(hardware_interface::CommandInterface(
                wheel_l_[i].name, hardware_interface::HW_IF_VELOCITY, &wheel_l_[i].cmd));
        }

        for(size_t i = 0; i < n/2; ++i)
        {
            command_interfaces.emplace_back(hardware_interface::CommandInterface(
                wheel_r_[i].name, hardware_interface::HW_IF_VELOCITY, &wheel_r_[i].cmd));
        }

        return command_interfaces;
    }
    
    hardware_interface::CallbackReturn SwarmBaseHardware::on_configure(
        const rclcpp_lifecycle::State & /*previous_state*/)
    {
        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Configuring ...please wait...");

        // Start spinning the node in a separate thread
        stop_spin_thread_ = false;
        spin_thread_ = std::thread([this]()
                                   {
                rclcpp::Rate rate(100);  // Adjust the loop rate as needed
                while (rclcpp::ok() && !stop_spin_thread_) {
                    rclcpp::spin_some(hardware_node_);
                    rate.sleep();
                } });


        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Successfully configured!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn SwarmBaseHardware::on_cleanup(
        const rclcpp_lifecycle::State & /*previous_state*/)
    {
        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Cleaning up ...please wait...");

        // Reset ROS communication handles (example: publisher/subscriber)
        encoder_readings_sub_.reset();
        wheel_vel_pub_.reset(); // change according to the name of publisher

        // Stop the spin thread safely
        stop_spin_thread_ = true;
        if (spin_thread_.joinable())
        {
            spin_thread_.join(); // Wait for the thread to finish
        }

        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Successfully cleaned up!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn SwarmBaseHardware::on_activate(
        const rclcpp_lifecycle::State & /*previous_state*/)
    {
        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Activating ...please wait...");

        rclcpp::sleep_for(std::chrono::seconds(1));

        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Successfully activated!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::CallbackReturn SwarmBaseHardware::on_deactivate(
        const rclcpp_lifecycle::State & /*previous_state*/)
    {
        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Deactivating ...please wait...");

        stop_spin_thread_ = true;
        if (spin_thread_.joinable())
        {
            spin_thread_.join();
        }

        RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), "Successfully deactivated!");

        return hardware_interface::CallbackReturn::SUCCESS;
    }

    hardware_interface::return_type SwarmBaseHardware::read(
        const rclcpp::Time & /*time*/, const rclcpp::Duration &period)
    {
        size_t n = info_.joints.size();

        if (!encoder_readings_)
        {
            // RCLCPP_WARN(rclcpp::get_logger(""), "encoder_readings_ is not initialized yet!");
            // return;
        }
        else if (encoder_readings_->data.empty())
        {
            RCLCPP_WARN(rclcpp::get_logger(""), "Received empty Float32MultiArray!");
            // return;
        }
        else
        {
            for(size_t i = 0; i < n/2; ++i)
                wheel_l_[0].enc = encoder_readings_->data[0];
            for(size_t i = 0; i < n/2; ++i)
                wheel_r_[0].enc = -encoder_readings_->data[1];
        }

        double delta_seconds = period.seconds();

        for(size_t i = 0; i < n/2; ++i)
        {
            double pos_prev = wheel_l_[i].pos;
            wheel_l_[i].pos = wheel_l_[i].calc_enc_angle();
            wheel_l_[i].vel = (wheel_l_[i].pos - pos_prev) / delta_seconds;
        }

        for(size_t i = 0; i < n/2; ++i)
        {
            double pos_prev = wheel_r_[i].pos;
            wheel_r_[i].pos = wheel_r_[i].calc_enc_angle();
            wheel_r_[i].vel = (wheel_r_[i].pos - pos_prev) / delta_seconds;
        }

        return hardware_interface::return_type::OK;
    }

    hardware_interface::return_type SwarmBaseHardware::write(
        const rclcpp::Time & time, const rclcpp::Duration & period)
    {
        (void)time;
        (void)period;

        auto wheel_vel_ = std::make_unique<std_msgs::msg::UInt16MultiArray>();

        uint16_t* left_wheel_vel = wheel_l_[0].calc_steps_per_sec(wheel_l_[0].cmd);
        uint16_t* right_wheel_vel = wheel_r_[0].calc_steps_per_sec(wheel_r_[0].cmd);

        // // Convert wheel velocities to linear and angular velocity
        // wheel_vel_->linear.x = (left_wheel_vel + right_wheel_vel) / 2.0;
        // wheel_vel_->angular.z = (right_wheel_vel - left_wheel_vel) / cfg_.wheel_separation;

        wheel_vel_->data.push_back(left_wheel_vel[0]);
        wheel_vel_->data.push_back(left_wheel_vel[1]);
        wheel_vel_->data.push_back(right_wheel_vel[0]);
        wheel_vel_->data.push_back(right_wheel_vel[1]);

        wheel_vel_pub_->publish(std::move(wheel_vel_));

        // RCLCPP_INFO(rclcpp::get_logger("SwarmBaseHardware"), " %f, %f", wheel_l_[0].enc, wheel_r_[0].enc);

        return hardware_interface::return_type::OK;
    }
}  // namespace swarm_base

#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(swarm_base::SwarmBaseHardware, hardware_interface::SystemInterface) // registers SwarmBaseHardware as a plugin under the hardware_interface::SystemInterface category,
                                                                                           //  it makes it discoverable to swarm_base.xml