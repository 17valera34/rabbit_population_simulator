CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = main
SRC = src/main.c src/logistic.c src/plot_png.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) -lm

# Пресеты: slow, fast, overshoot
run_slow: $(TARGET)
	./$(TARGET) -K 1000 -N 5 -r 0.05 -d 0.1 -I 200 \
	-o examples/slow_growth.csv \
	-p examples/slow_growth.png

run_fast: $(TARGET)
	./$(TARGET) -K 100000 -N 100 -r 0.5 -d 0.1 -I 30 \
	-o examples/fast_growth.csv \
	-p examples/fast_growth.png

run_overshoot: $(TARGET)
	./$(TARGET) -K 500 -N 800 -r 0.4 -d 0.1 -I 30 \
	-o examples/overshoot.csv \
	-p examples/overshoot.png

# Автоматический запуск всех трёх пресетов
run_all: run_slow run_fast run_overshoot

clean:
	rm -f $(TARGET)
	rm -f examples/*.csv examples/*.png

.PHONY: all run_slow run_fast run_overshoot run_all clean

