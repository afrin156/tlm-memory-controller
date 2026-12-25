CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDLIBS = -lsystemc

memctrl_sim: src/*.cpp src/*.h
	$(CXX) $(CXXFLAGS) src/main.cpp -o memctrl_sim $(LDLIBS)

run: memctrl_sim
	./memctrl_sim

clean:
	rm -f memctrl_sim *.vcd
