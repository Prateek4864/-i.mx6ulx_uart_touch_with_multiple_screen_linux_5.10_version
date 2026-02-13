# Name of the output application
APP = working_uart_touch_screen

# Directory Setup
LVGL_DIR = lvgl
LV_DRIVERS_DIR = lv_drivers
BUILD_DIR = build

# Compiler (from your environment)
CC ?= arm-poky-linux-gnueabi-gcc

# Compilation Flags
# Added -MMD to generate dependency files automatically
CFLAGS = -O2 -Wall \
    -I. \
    -I$(LVGL_DIR) \
    -I$(LVGL_DIR)/src \
    -I$(LV_DRIVERS_DIR) \
    -I$(LV_DRIVERS_DIR)/display \
    -I$(LV_DRIVERS_DIR)/indev \
    -DLV_CONF_INCLUDE_SIMPLE \
    -DLV_DRV_CONF_INCLUDE_SIMPLE \
    -DUSE_FBDEV=1 \
    -DUSE_EVDEV=1 \
    -MMD -MP

# Libraries
LDFLAGS = -lm -lpthread
#LDFLAGS = -lm -lpthread -lv4l2

# Gather LVGL Core Sources
LVGL_SRC = $(shell find $(LVGL_DIR)/src -name "*.c")

# Gather Driver Sources
LV_DRIVERS_SRC = $(LV_DRIVERS_DIR)/display/fbdev.c \
                 $(LV_DRIVERS_DIR)/indev/evdev.c

# Your specific app files (Ensure my_background_img.c exists)
APP_SRC = main.c \
          uart.c \
          screen_dashboard.c \
          system_setup_screen.c \
          screen_operator_view.c \
          navigation.c \
           screen_operatorview_Base.c \
          screen_system_setup.c \
          screen_dashboard_background.c 
          

# Combined Source List
SRCS = $(APP_SRC) $(LVGL_SRC) $(LV_DRIVERS_SRC)

# Object files placed into the build directory
OBJS = $(addprefix $(BUILD_DIR)/, $(SRCS:.c=.o))
DEPS = $(OBJS:.o=.d)

# Default Target
all: $(APP)

# Linking the final application
$(APP): $(OBJS)
	@echo "Linking $@..."
	@$(CC) -o $@ $(OBJS) $(LDFLAGS)
	@echo "Build Complete!"

# Compiling Source Files
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

# Include automatic dependencies (handles header file changes)
-include $(DEPS)

# Clean
clean:
	@echo "Cleaning build files..."
	@rm -rf $(BUILD_DIR) $(APP)

.PHONY: all clean
