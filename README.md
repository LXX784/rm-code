# length_mean_node

Publisher sends 3 arrays every second, one is empty. Subscriber computes mean and counts elements >= 3.0.

## Run
ros2 run length_mean_node array_publisher
ros2 run length_mean_node array_subscriber
## Results
[1,2,3,4,5] mean 3.0, count >= 3.0 =3
[2,4,6] mean 4.0, count >= 3.0 =2
[] empty, mean = nullopt, count = 0
Empty array mean returns nullopt, not 0, because 0 is a valid mean

## Nodes and Topics
Publisher node: array_publisher,publishes on array_topic
Subscriber node: array_subscriber,subscribes array_topic,publishes mean on mean_topic
Message type: example_interfaces/Float64MultiArray 

## Build
source /opt/ros/humble/setup.bash
cd ~/ros2_ws
colcon build --packages-select length_mean_node
source install/setup.bash

## Problems and Solutions
1. Empty array mean returns nullopt instead of 0, because 0 is a valid mean.
2. Threshold check uses >=, so elements equal to the threshold are counted.
3. The 2-D vector in the publisher is stored as three 1-D vectors before publishing.
4. SharedPtr was misspelled as SharePtr and caused a compile error; fixed the spelling.
