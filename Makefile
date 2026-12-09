CC := gcc
CFLAGS := -std=c99 -Wall -Wextra -O2
DEPFLAGS := -MMD -MP
LDFLAGS := 
LDLIBS := -lm

BIN_DIR := bin
SRC_DIR := src
TEST_DIR := $(SRC_DIR)/test
BUILD_DIR := build
ARCHIVE_DIR := VRI

TARGET := $(BIN_DIR)/vri

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

TEST_SRCS := $(wildcard $(TEST_DIR)/*.c)
TEST_BINS := $(patsubst $(TEST_DIR)/%.c,$(BIN_DIR)/%,$(TEST_SRCS))
TEST_OBJS := $(patsubst $(TEST_DIR)/%.c,$(BUILD_DIR)/test/%.o,$(TEST_SRCS))

DEPS := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: all test archive clean

all: $(TARGET)

test: $(TEST_BINS)
	@for t in $(TEST_BINS); do \
		echo "Rodando $$t..."; \
		./$$t || exit 1; \
	done

# Binario principal
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Arquivos objeto 
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# Executaveis de teste
$(BIN_DIR)/test_%: $(BUILD_DIR)/test/test_%.o $(filter-out $(BUILD_DIR)/main.o,$(OBJS)) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BIN_DIR)/test_render: $(BUILD_DIR)/test/test_render.o $(filter-out $(BUILD_DIR)/main.o $(BUILD_DIR)/volume.o,$(OBJS)) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# Objetos dos testes
$(BUILD_DIR)/test/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -I$(SRC_DIR) -c $< -o $@

# Diretorios
$(BIN_DIR) $(BUILD_DIR):
	mkdir -p $@

-include $(DEPS)

archive: $(SRCS)
	@mkdir -p $(ARCHIVE_DIR)
	@cp -r $(SRC_DIR) $(ARCHIVE_DIR)
	@cp Makefile $(ARCHIVE_DIR)
	@cp README.md $(ARCHIVE_DIR)
	@7z a -t7z $(ARCHIVE_DIR).7z $(ARCHIVE_DIR)
	@rm -rf $(ARCHIVE_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TEST_BINS)