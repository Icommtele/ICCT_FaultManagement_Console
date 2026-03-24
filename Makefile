CXX=g++
CXXFLAGS=-std=c++17 -Wall -pthread

OUTDIR=Output
TARGET=$(OUTDIR)/trap_collector

SRC=main.cpp udp_listener.cpp trap_parser.cpp event_queue.cpp sender.cpp syslog_listener.cpp
OBJ=$(patsubst %.cpp,$(OUTDIR)/%.o,$(SRC))

all: $(TARGET)

$(OUTDIR):
	mkdir -p $(OUTDIR)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) -pthread -lnetsnmp

$(OUTDIR)/%.o: %.cpp | $(OUTDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OUTDIR)
