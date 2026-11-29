# hik_camera_publisher
ROS2 Humble 海康相机图像发布节点

## 功能说明
基于海康 MVS SDK 开发，启动后枚举相机设备，成功连接则发布图像话题；未检测到相机时输出提示"No Hik camera found!"。

## 依赖
- ROS2 Humble
- OpenCV
- cv_bridge
- 海康 MVS SDK

## 编译
```bash
cd ~/ros2_ws
colcon build --packages-select hik_camera_publisher
source install/setup.bash
