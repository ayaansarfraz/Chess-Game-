FROM ubuntu:24.04 as chessgraphic

# avoid interactive installation
ENV DEBIAN_FRONTEND=noninteractive

# install necessary tools, compilers, and X11 libraries
RUN apt-get update && \
    apt-get install -y \
    g++-14 \
    make \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev \
    && rm -rf /var/lib/apt/lists/*

# set working directory
WORKDIR /workspace

# copy project files
COPY . /workspace/

# set compiler environment variable
ENV CXX=g++-14

# set default command
CMD ["bash"] 
