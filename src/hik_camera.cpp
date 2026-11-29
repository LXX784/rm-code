extern "C"{
#include <MvCameraControl.h>
}
#include "hik_camera_publisher/hik_camera.hpp"
#include <cstring>

HikCameraPublisher::HikCameraPublisher()
: Node("hik_camera_node"), handle_(nullptr), is_opened_(false)
{
    img_pub_ = this->create_publisher<sensor_msgs::msg::Image>("camera/image_raw", 10);

   MV_CC_DEVICE_INFO_LIST dev_list;
memset(&dev_list, 0, sizeof(MV_CC_DEVICE_INFO_LIST));
MV_CC_EnumDevices(MV_GIGE_DEVICE | MV_USB_DEVICE, &dev_list);
    if(dev_list.nDeviceNum == 0)
    {
        RCLCPP_ERROR(this->get_logger(), "No Hik camera found!");
        return;
    }

    MV_CC_DEVICE_INFO* dev_info = dev_list.pDeviceInfo[0];
    MV_CC_CreateHandle(&handle_, dev_info);
    if(MV_CC_OpenDevice(handle_) != MV_OK)
    {
        RCLCPP_ERROR(this->get_logger(), "Open camera failed");
        return;
    }
    is_opened_ = true;
    MV_CC_StartGrabbing(handle_);
    RCLCPP_INFO(this->get_logger(), "Hik camera started, publishing...");

    timer_ = this->create_wall_timer(std::chrono::milliseconds(30),
        std::bind(&HikCameraPublisher::capture_callback, this));
}

void HikCameraPublisher::capture_callback()
{
    if(!is_opened_) return;

    MV_FRAME_OUT frame;
    memset(&frame, 0, sizeof(MV_FRAME_OUT));
    if(MV_CC_GetImageBuffer(handle_, &frame, 1000) != MV_OK)
        return;

    cv::Mat img(frame.stFrameInfo.nHeight, frame.stFrameInfo.nWidth, CV_8UC1, frame.pBufAddr);
    if(frame.stFrameInfo.enPixelType == PixelType_Gvsp_BGR8_Packed)
    {
        img = cv::Mat(frame.stFrameInfo.nHeight, frame.stFrameInfo.nWidth, CV_8UC3, frame.pBufAddr);
    }

    auto msg = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", img).toImageMsg();
    msg->header.stamp = this->get_clock()->now();
    img_pub_->publish(*msg);

    MV_CC_FreeImageBuffer(handle_, &frame);
}

HikCameraPublisher::~HikCameraPublisher()
{
    if(is_opened_)
    {
        MV_CC_StopGrabbing(handle_);
        MV_CC_CloseDevice(handle_);
        MV_CC_DestroyHandle(handle_);
    }
}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<HikCameraPublisher>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
