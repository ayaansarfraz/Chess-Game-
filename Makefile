CXX = g++-14					# compiler
CXXFLAGS = -std=c++20 -g -Wall -MMD			# compiler flags
LDFLAGS = -lX11                      # 添加X11库链接

OBJS = piece.o move.o subject.o rook.o knight.o bishop.o queen.o king.o pawn.o board.o player.o computerplayerlv1.o computerplayerlv2.o computerplayerlv3.o humanplayer.o game.o setupmode.o textdisplay.o graphicsdisplay.o commandinterpreter.o main.o


all: chess

chess: $(OBJS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o chess $(OBJS) $(LDFLAGS)

# graphicsdemo - 用于测试图形界面
graphicsdemo: graphicsdemo.o board.o piece.o move.o subject.o observer.o rook.o knight.o bishop.o queen.o king.o pawn.o graphicsdisplay.o
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o graphicsdemo $^ $(LDFLAGS)

# main.o
main.o: main.cc commandinterpreter.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c main.cc -o main.o

# graphicsdemo.o
graphicsdemo.o: graphicsdemo.cc board.h graphicsdisplay.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c graphicsdemo.cc -o graphicsdemo.o

# commandinterpreter.o
commandinterpreter.o: commandinterpreter.cc commandinterpreter.h game.h player.h move.h setupmode.h textdisplay.h graphicsdisplay.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c commandinterpreter.cc -o commandinterpreter.o

# textdisplay.o
textdisplay.o: textdisplay.cc textdisplay.h observer.h board.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c textdisplay.cc -o textdisplay.o

# graphicsdisplay.o
graphicsdisplay.o: graphicsdisplay.cc graphicsdisplay.h observer.h board.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c graphicsdisplay.cc -o graphicsdisplay.o

# piece.o
piece.o: piece.cc piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c piece.cc -o piece.o

#  move.o
move.o: move.cc move.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c move.cc -o move.o

# subject.o
subject.o: subject.cc subject.h observer.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c subject.cc -o subject.o

# pieces 
rook.o: rook.cc rook.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c rook.cc -o rook.o

knight.o: knight.cc knight.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c knight.cc -o knight.o

bishop.o: bishop.cc bishop.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c bishop.cc -o bishop.o

queen.o: queen.cc queen.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c queen.cc -o queen.o

king.o: king.cc king.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c king.cc -o king.o

pawn.o: pawn.cc pawn.h piece.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c pawn.cc -o pawn.o

#  board.o
board.o: board.cc board.h rook.h knight.h bishop.h queen.h king.h pawn.h subject.h piece.h move.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c board.cc -o board.o

#  player.o // to be done
player.o: player.cc player.h board.h move.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c player.cc -o player.o


# computerplayerlv1.o
computerplayerlv1.o: computerplayerlv1.cc  player.h 
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c computerplayerlv1.cc -o computerplayerlv1.o

# computerplayerlv2.o
computerplayerlv2.o: computerplayerlv2.cc  player.h 
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c computerplayerlv2.cc -o computerplayerlv2.o

# computerplayerlv3.o
computerplayerlv3.o: computerplayerlv3.cc  player.h 
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c computerplayerlv3.cc -o computerplayerlv3.o

# humanplayer.o
humanplayer.o: humanplayer.cc  player.h 
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c humanplayer.cc -o humanplayer.o


# game.o
game.o: game.cc game.h board.h player.h move.h setupmode.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c game.cc -o game.o

# setupmode.o
setupmode.o: setupmode.cc setupmode.h board.h piece.h move.h
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c setupmode.cc -o setupmode.o


# clean up
clean:
	rm -f *.o *.d chess graphicsdemo

.PHONY: all clean

