FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV ROS_DISTRO=humble

# Base tools + universe repo
RUN apt update && apt install -y \
    software-properties-common \
    curl \
    gnupg \
    lsb-release \
    git \
    build-essential \
    cmake \
    && add-apt-repository universe

# ROS 2 key
RUN curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key \
    | gpg --dearmor -o /usr/share/keyrings/ros-archive-keyring.gpg

# ROS 2 repo
RUN echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] \
    http://packages.ros.org/ros2/ubuntu $(lsb_release -cs) main" \
    > /etc/apt/sources.list.d/ros2.list

# ROS 2 + tools
RUN apt update && apt install -y \
    ros-humble-desktop \
    ros-humble-mavros \
    ros-humble-mavros-extras \
    python3-colcon-common-extensions \
    python3-rosdep \
    python3-vcstool


# rosdep init
RUN rosdep init && rosdep update

WORKDIR /ros2_ws
SHELL ["/bin/bash", "-c"]
RUN echo "source /opt/ros/humble/setup.bash" >> ~/.bashrc

# PX4 dependencies
RUN apt update && apt install -y \
    python3-pip \
    python3-jinja2 \
    python3-empy \
    python3-numpy \
    python3-yaml \
    ninja-build \
    exiftool \
    wget \
    unzip

# PX4
WORKDIR /opt
RUN git clone https://github.com/PX4/PX4-Autopilot.git --recursive
WORKDIR /opt/PX4-Autopilot
RUN bash ./Tools/setup/ubuntu.sh --no-nuttx

# ---------- Micro XRCE-DDS Agent ----------
WORKDIR /opt
RUN git clone https://github.com/eProsima/Micro-XRCE-DDS-Agent.git && \
    cd Micro-XRCE-DDS-Agent && \
    mkdir build && cd build && \
    cmake .. && \
    make -j$(nproc) && \
    make install && \
    ldconfig