# ==============================
# Build targets
# ==============================
#
#  make            -> build + run simulation binary (for laptop/desktop)
#  make sim        -> build simulation binary
#  make sim-run    -> run simulation (ARGS="--interactive" etc.)
#
#  make rpi        -> build Raspberry Pi binary (links libgpiod)
#  make rpi-run    -> run on Raspberry Pi (requires GPIO + libgpiod)
#
# Examples:
#   make sim-run ARGS="--interactive"
#   make sim-run ARGS="--random 20 --seed 42"
#

# Compilers / flags
CXX := g++
INC_DIR := include
CXXFLAGS_BASE := -Wall -Werror -std=c++17 -I$(INC_DIR)

# ML sources (platform-independent)
ML_SOURCES := \
    source/ml/dense_layer/dense_layer.cpp \
    source/ml/dense_layer/stub.cpp \
    source/ml/neural_network/single_layer.cpp

MAIN_SOURCE := source/main.cpp

# Raspberry Pi GPIO sources
RPI_SOURCES := \
    source/driver/button/rpi.cpp \
    source/driver/gpio/rpi.cpp \
    source/driver/led/rpi.cpp

# Output binaries
SIM_TARGET := project2_sim
RPI_TARGET := project2_rpi

.PHONY: default sim sim-run rpi rpi-run clean

default: sim-run

# ------------------------------
# Simulation build (no libgpiod)
# ------------------------------
sim: $(SIM_TARGET)

$(SIM_TARGET): $(MAIN_SOURCE) $(ML_SOURCES)
	@$(CXX) $(MAIN_SOURCE) $(ML_SOURCES) -o $(SIM_TARGET) $(CXXFLAGS_BASE)

sim-run: sim
	@./$(SIM_TARGET) --simulate $(ARGS)

# ------------------------------
# Raspberry Pi build (libgpiod)
# ------------------------------
rpi: $(RPI_TARGET)

$(RPI_TARGET): $(MAIN_SOURCE) $(ML_SOURCES) $(RPI_SOURCES)
	@$(CXX) $(MAIN_SOURCE) $(ML_SOURCES) $(RPI_SOURCES) -o $(RPI_TARGET) $(CXXFLAGS_BASE) -DRPI -lgpiod

rpi-run: rpi
	@./$(RPI_TARGET) $(ARGS)

clean:
	@rm -f $(SIM_TARGET) $(RPI_TARGET)
