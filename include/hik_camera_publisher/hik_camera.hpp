#ifndef HIK_CAMERA_PUBLISHER_HPP
#define HIK_CAMERA_PUBLISHER_HPP

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

#include "MvCameraControl.h"

class HikCameraPublisher : public rclcpp::Node
{
public:
    HikCameraPublisher();
    ~HikCameraPublisher();

private:
    void capture_callback();
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr img_pub_;
    rclcpp::TimerBase::SharedPtr timer_;

    void *handle_;
    bool is_opened_;
};
#endif
