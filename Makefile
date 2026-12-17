CXXFLAGS += -Wall -Wextra -std=c++14

run: paint
	@./paint

SRCS := $(wildcard *.cpp)
# TODO: sub str
OBJS := main.o pod_point.o pod_frame.o idraw.o idraw_pt.o idraw_rectangle.o

example:
	@echo $(SRCS)
	@echo $(OBJS)

clean:
	@$(RM) -rf paint $(OBJS)

paint: $(OBJS)
	$(CXX) $^ -o $@