CXX = clang++
CXXFLAGS = -std=c++11 -Wall -g
TARGET = AI面板识别
SRCDIR = .
OBJDIR = ../obj
BINDIR = ../bin

# 自动查找所有cpp文件
SRC = $(wildcard $(SRCDIR)/*.cpp)
# 将cpp文件名替换为对应的o文件名
OBJ = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRC))
EXE = $(BINDIR)/$(TARGET)

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJ) | $(BINDIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BINDIR):
	mkdir -p $(BINDIR)

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(BINDIR)

run: $(EXE)
	./$(EXE)