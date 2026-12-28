.PHONY: help build run run-test clean dev-up linux-build linux-run shell down

BUILD_DIR       := build
LINUX_BUILD_DIR := .data/build
BIN             := video
TEST_SOURCE     := videotestsrc pattern=ball ! video/x-raw,width=640,height=480,framerate=30/1

help: ## список команд
	@grep -E '^[a-z-]+:.*## ' $(MAKEFILE_LIST) | awk 'BEGIN {FS = ":.*## "}; {printf "  %-12s %s\n", $$1, $$2}'

# ---- нативно на Маку ----

build: ## зібрати на Маку (cmake налаштовується сам при першому запуску)
	@test -f $(BUILD_DIR)/build.ninja || cmake -S . -B $(BUILD_DIR) -G Ninja -DCMAKE_BUILD_TYPE=Debug
	cmake --build $(BUILD_DIR)

run: build ## зібрати й запустити на Маку (джерело — з VIDEO_SOURCE або типове в коді)
	./$(BUILD_DIR)/$(BIN)

run-test: build ## запустити на Маку з тестовою картинкою замість камери
	VIDEO_SOURCE="$(TEST_SOURCE)" ./$(BUILD_DIR)/$(BIN)

clean: ## видалити нативну збірку
	rm -rf $(BUILD_DIR)

# ---- Linux у Docker ----

dev-up: ## підняти контейнер розробки (з перезбиранням образу)
	docker compose up -d --build video-dev

linux-build: ## зібрати в Linux-контейнері
	docker compose exec video-dev sh -c 'test -f $(LINUX_BUILD_DIR)/build.ninja || cmake -S . -B $(LINUX_BUILD_DIR) -G Ninja -DCMAKE_BUILD_TYPE=Debug; cmake --build $(LINUX_BUILD_DIR)'

linux-run: linux-build ## зібрати й запустити в Linux-контейнері (джерело — VIDEO_SOURCE з compose)
	docker compose exec video-dev ./$(LINUX_BUILD_DIR)/$(BIN)

shell: ## консоль у контейнері
	docker compose exec video-dev bash

down: ## зупинити контейнер
	docker compose down