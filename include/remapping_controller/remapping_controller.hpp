#ifndef __REMAPPING_CONTROLLER__REMAPPING_CONTROLLER__HPP__
#define __REMAPPING_CONTROLLER__REMAPPING_CONTROLLER__HPP__

#include <controller_interface/chainable_controller_interface.hpp>
#include <rclcpp/rclcpp.hpp>
#include "remapping_controller/remapping_controller_parameters.hpp"
#include "hardware_interface/handle.hpp"
#include "trajectory_msgs/msg/joint_trajectory_point.hpp"

namespace remapping_controller
{

/**
 * @class RemappingController
 * @brief A ROS 2 chainable controller that remaps hardware interfaces from one set to another.
 * 
 * This controller extends ChainableControllerInterface to provide flexible remapping of command
 * and state interfaces. It supports remapping of position, velocity, acceleration, and effort
 * interfaces while maintaining compatibility with the ros2_control framework.
 */
class RemappingController : public controller_interface::ChainableControllerInterface
{
public:
  /**
   * @brief Constructor for RemappingController.
   * 
   * Initializes the controller with default parameters and interface flags.
   */
  RemappingController();

  /**
   * @brief Initialize the controller.
   * 
   * This method is called once when the controller is first created. It sets up the
   * parameter listener and performs initial validation of the controller configuration.
   * 
   * @return CallbackReturn indicating success or failure of initialization.
   */
  controller_interface::CallbackReturn on_init() override;

  /**
   * @brief Configure the controller before activation.
   * 
   * This method is called before the controller is activated. It loads parameters,
   * sets up the remapping configuration, and prepares all necessary data structures.
   * 
   * @param previous_state The lifecycle state before this transition.
   * @return CallbackReturn indicating success or failure of configuration.
   */
  controller_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State &previous_state) override;

  /**
   * @brief Activate the controller.
   * 
   * This method is called when the controller transitions to the active state. It performs
   * final initialization of command and state interfaces and prepares for command processing.
   * 
   * @param previous_state The lifecycle state before this transition.
   * @return CallbackReturn indicating success or failure of activation.
   */
  controller_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State &previous_state) override;

  /**
   * @brief Deactivate the controller.
   * 
   * This method is called when the controller transitions from active to inactive state.
   * It performs cleanup and stops command processing.
   * 
   * @param previous_state The lifecycle state before this transition.
   * @return CallbackReturn indicating success or failure of deactivation.
   */
  controller_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State &previous_state) override;

  /**
   * @brief Get the configuration for command interfaces.
   * 
   * This method specifies which command interfaces (e.g., position, velocity) the controller
   * requires from the hardware. The configuration is determined by the parameters and available interfaces.
   * 
   * @return InterfaceConfiguration describing required command interfaces.
   */
  controller_interface::InterfaceConfiguration command_interface_configuration() const override;

  /**
   * @brief Get the configuration for state interfaces.
   * 
   * This method specifies which state interfaces (e.g., position, velocity feedback) the controller
   * requires from the hardware. The configuration is determined by the parameters and available interfaces.
   * 
   * @return InterfaceConfiguration describing required state interfaces.
   */
  controller_interface::InterfaceConfiguration state_interface_configuration() const override;

  /**
   * @brief Update reference values from external subscribers.
   * 
   * This method is called to receive and process reference trajectories or setpoints from
   * subscribers (e.g., trajectory messages). It updates the internal reference state based
   * on incoming commands.
   * 
   * @param time The current time.
   * @param period The time elapsed since the last update.
   * @return return_type indicating success or failure of the update.
   */
  controller_interface::return_type update_reference_from_subscribers(
    const rclcpp::Time & time, const rclcpp::Duration & period) override;

  /**
   * @brief Update and write commands to hardware interfaces.
   * 
   * This method is called at every control cycle to compute new commands based on the current
   * reference and write them to the hardware command interfaces. It performs the core remapping logic.
   * 
   * @param time The current time.
   * @param period The time elapsed since the last update.
   * @return return_type indicating success or failure of the update.
   */
  controller_interface::return_type update_and_write_commands(const rclcpp::Time &time, const rclcpp::Duration &period) override;

  /**
   * @brief Export reference interfaces for downstream controllers.
   * 
   * This method exports the internal reference state as interfaces that can be used by
   * other chainable controllers in the control chain. Enables chaining of controllers.
   * 
   * @return A vector of CommandInterface objects representing the exported references.
   */
  std::vector<hardware_interface::CommandInterface> on_export_reference_interfaces() override;

protected:
  std::shared_ptr<ParamListener> param_listener_;  ///< Listener for dynamic parameter updates.
  Params params_;  ///< Current controller parameters loaded from YAML.
  
  bool has_position_command_interface_;  ///< Flag indicating if position command interface is available.
  bool has_velocity_command_interface_;  ///< Flag indicating if velocity command interface is available.
  bool has_acceleration_command_interface_;  ///< Flag indicating if acceleration command interface is available.
  bool has_effort_command_interface_;  ///< Flag indicating if effort command interface is available.

  std::vector<std::reference_wrapper<double>> position_reference_;  ///< References to position command values.
  std::vector<std::reference_wrapper<double>> velocity_reference_;  ///< References to velocity command values.
  std::vector<std::reference_wrapper<double>> acceleration_reference_;  ///< References to acceleration command values.
  trajectory_msgs::msg::JointTrajectoryPoint reference_, last_reference_;  ///< Current and previous trajectory references.
  size_t num_joints_ = 0, num_interfaces_ = 0;  ///< Number of joints and total interfaces.

  std::vector<double> last_commanded_;  ///< Stores the last commanded values for filtering or validation.
};

}  // namespace remapping_controller

#endif // __REMAPPING_CONTROLLER__REMAPPING_CONTROLLER__HPP__