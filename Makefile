# 交叉编译器（空 = 本机 gcc）
CROSS_COMPILE ?= 
CC      = $(CROSS_COMPILE)gcc
CXX     = $(CROSS_COMPILE)g++

# 自动获取 libgpiod 的编译/链接参数
CXXFLAGS  = -Wall -g `pkg-config --cflags libgpiod`
LDFLAGS = `pkg-config --libs libgpiod`

# 目标文件
TARGET = main
SRCS   = main.cpp

# 默认规则：生成可执行文件
$(TARGET): $(SRCS)
	$(CXX) $^ -o $@ $(CXXFLAGS) $(LDFLAGS)

# 清理
clean:
	rm -f $(TARGET)

# 安装（可选）
install: $(TARGET)
	sudo cp $(TARGET) /usr/local/bin