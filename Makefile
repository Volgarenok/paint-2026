CXXFLAGS = -std=c++14 -Wall -Wextra -Werror
OBJ = main.o pod_point.o idraw.o idraw_pt.o idraw_rect.o

run: paint
	@./paint

paint: $(OBJ)
	$(CXX) $(OBJ) -o $@

main.o: idraw.hpp idraw_pt.hpp idraw_rect.hpp pod_point.hpp
pod_point.o: pod_point.hpp
idraw.o: idraw.hpp pod_point.hpp
idraw_pt.o: idraw_pt.hpp idraw.hpp pod_point.hpp
idraw_rect.o: idraw_rect.hpp idraw.hpp pod_point.hpp

clean:
	$(RM) $(OBJ) paint
