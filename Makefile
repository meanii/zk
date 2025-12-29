.PHONY: clean build run

NAME=zk
BUILD=build

clean:
	@rm -rf ./$(BUILD)

build: clean
	@mkdir $(BUILD)
	@gcc main.c -o $(BUILD)/$(NAME)

run: build
	./$(BUILD)/$(NAME)
