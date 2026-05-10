CXX      = g++
CXXFLAGS = -pthread
OBJS     = main.o bmp.o mutex.o blur.o

GaussianBlur: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) GaussianBlur