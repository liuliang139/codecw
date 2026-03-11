# ============================================================================
# 编译配置
# ============================================================================

# 编译器
CC = gcc
# 编译选项
CFLAGS = -Wall -Wextra -O0 -g -std=gnu11  # 改为gnu11以支持GNU扩展
CFLAGS += -D_GNU_SOURCE  # 启用GNU扩展，包含strtok_r等函数

# 预处理器定义
DEFINES = -D_GNU_SOURCE  # 确保定义_GNU_SOURCE宏

# 链接选项
LDFLAGS = 
# 链接库
LIBS = -lpthread -lm

# ============================================================================
# 目录配置
# ============================================================================

# 源文件目录
SRC_DIR = src
# 头文件目录
INC_DIR = include
# 对象文件目录
OBJ_DIR = obj
# 二进制文件目录
BIN_DIR = bin

# ============================================================================
# 目标文件配置
# ============================================================================

# 最终可执行文件名
TARGET = myapp

# ============================================================================
# 外部库配置
# ============================================================================

# POSIX实时扩展库（包含strtok_r等函数）
LIBS += -lrt

# 其他常用库（按需取消注释）
# LIBS += -ldl        # 动态加载
# LIBS += -lcrypto -lssl  # OpenSSL
# LIBS += -lsqlite3   # SQLite
# LIBS += -lz         # 压缩
# LIBS += -lncurses   # 终端界面
# LIBS += -lpcre      # 正则表达式

# ============================================================================
# 特性定义（按需启用）
# ============================================================================

# 启用POSIX和GNU扩展（解决strtok_r等问题）
DEFINES += -D_POSIX_C_SOURCE=200809L
DEFINES += -D_XOPEN_SOURCE=700

# ============================================================================
# 自动查找文件和目录
# ============================================================================

# 查找所有源文件和头文件目录
SRC_SUBDIRS := $(shell find $(SRC_DIR) -type d 2>/dev/null || echo $(SRC_DIR))
INC_SUBDIRS := $(shell find $(INC_DIR) -type d 2>/dev/null || echo $(INC_DIR))

# 如果没有找到子目录，使用顶层目录
ifeq ($(SRC_SUBDIRS),)
SRC_SUBDIRS = $(SRC_DIR)
endif

ifeq ($(INC_SUBDIRS),)
INC_SUBDIRS = $(INC_DIR)
endif

# 构建包含路径
INCLUDES := $(addprefix -I,$(INC_SUBDIRS))

# 查找所有源文件
SRCS := $(shell find $(SRC_DIR) -name "*.c" 2>/dev/null)
ifeq ($(SRCS),)
# 如果find失败，使用通配符
SRCS := $(wildcard $(SRC_DIR)/*.c) $(foreach dir,$(SRC_SUBDIRS),$(wildcard $(dir)/*.c))
SRCS := $(sort $(SRCS))
endif

# 生成对应的目标文件列表
OBJS := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# ============================================================================
# 创建必要的目录
# ============================================================================

# 获取所有需要的对象文件目录
OBJ_DIRS := $(sort $(dir $(OBJS)))

# 创建目录函数
define make-dir
$(if $(wildcard $(1)),,$(shell mkdir -p $(1)))
endef

# 创建目录
$(foreach dir,$(OBJ_DIRS),$(eval $(call make-dir,$(dir))))
$(eval $(call make-dir,$(BIN_DIR)))

# ============================================================================
# 编译目标
# ============================================================================

# 默认目标
all: $(TARGET)

# 链接目标文件生成可执行文件
$(TARGET): $(OBJS)
	@echo "Linking $(TARGET)..."
	$(CC) $(OBJS) $(LDFLAGS) $(LIBS) -o $@
	@echo " *******************************************************"
	@echo " *************Build completed successfully**************"
	@echo " *******************************************************"

# 编译源文件为目标文件
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

# ============================================================================
# 辅助目标
# ============================================================================

# 清理构建文件
clean:
	@echo "Cleaning build files..."
	@rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "✓ Clean completed!"

# 完全重新构建
rebuild: clean all

# 运行程序
run: $(TARGET)
	@echo "Running $(TARGET)..."
	@echo "========================================"
	@./$(TARGET)

# 调试版本
debug: CFLAGS += -DDEBUG -O0 -g3 -fsanitize=address -fno-omit-frame-pointer
debug: DEFINES += -DDEBUG
debug: LIBS += -lasan
debug: LDFLAGS += -fsanitize=address
debug: clean  # 先清理
	@echo "Creating debug build directories..."
	@mkdir -p $(BIN_DIR)
	@find $(SRC_DIR) -type d -exec mkdir -p $(OBJ_DIR)/{} \;
	@$(MAKE) all  # 然后编译
	@echo " Debug build completed with address sanitizer"

# 发布版本
release: CFLAGS := -Wall -Wextra -O3 -DNDEBUG -std=gnu11
release: rebuild
	@echo " Release build completed"

# 严格编译（用于检查潜在问题）
strict: CFLAGS := -Wall -Wextra -Werror -pedantic -std=c11 -O2 -g
strict: rebuild
	@echo " Strict build completed"

# 显示项目信息
info:
	@echo "=========================================="
	@echo "Project Information"
	@echo "=========================================="
	@echo "Target: $(TARGET)"
	@echo "Compiler: $(CC)"
	@echo "CFLAGS: $(CFLAGS)"
	@echo "DEFINES: $(DEFINES)"
	@echo "LDFLAGS: $(LDFLAGS)"
	@echo "LIBS: $(LIBS)"
	@echo "INCLUDES: $(INCLUDES)"
	@echo ""
	@echo "Source directories:"
	@for dir in $(SRC_SUBDIRS); do echo "  $$dir"; done
	@echo ""
	@echo "Include directories:"
	@for dir in $(INC_SUBDIRS); do echo "  $$dir"; done
	@echo ""
	@echo "Source files (total: $(words $(SRCS))):"
	@for file in $(SRCS); do echo "  $$file"; done
	@echo ""
	@echo "Object files (total: $(words $(OBJS))):"
	@for file in $(OBJS); do echo "  $$file"; done
	@echo "=========================================="

# 检查代码规范
check:
	@echo "Checking for common issues..."
	@for src in $(SRCS); do \
		echo "Checking $$src..."; \
		$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -fsyntax-only $$src 2>&1 | grep -v "warning: unused parameter" || true; \
	done
	@echo " Basic syntax check completed"

# 生成编译数据库（用于IDE）
compile_commands.json: clean
	@echo "Generating compile_commands.json..."
	@bear -- make

# ============================================================================
# 特殊构建目标
# ============================================================================

# POSIX兼容构建（最严格）
posix: CFLAGS := -Wall -Wextra -std=c99 -D_POSIX_C_SOURCE=200809L -O2
posix: rebuild
	@echo " POSIX compliant build completed"

# GNU扩展构建（支持更多函数）
gnu: CFLAGS := -Wall -Wextra -std=gnu11 -D_GNU_SOURCE -O2 -g
gnu: rebuild
	@echo " GNU extended build completed"

# 测试构建（忽略未使用参数警告）
test-build: CFLAGS := -Wall -Wextra -Wno-unused-parameter -std=gnu11 -D_GNU_SOURCE -O2 -g
test-build: rebuild
	@echo " Test build (warnings suppressed) completed"

# ============================================================================
# 声明伪目标
# ============================================================================

.PHONY: all clean rebuild run debug release strict info check posix gnu test-build