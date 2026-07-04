CXX= g++ -g -std=c++20
FILES = sources/main.o sources/order.o sources/exchange.o sources/company.o sources/shareholder.o sources/commandhandler.o
EXE= UTTrade

all : $(EXE)


$(EXE) : $(FILES)
	$(CXX) $^ -o $@
exchange.o : sources/exchange.cpp sources/exchange.hpp sources/shareholder.hpp sources/company.hpp sources/order.hpp sources/constants.hpp
	$(CXX) -c $< -o $@
company.o : sources/company.cpp sources/company.hpp sources/shareholder.hpp sources/order.hpp sources/constants.hpp
	$(CXX) -c $< -o $@
order.o : sources/order.cpp sources/order.hpp
	$(CXX) -c $< -o $@
shareholder.o : sources/shareholder.cpp sources/shareholder.hpp sources/order.hpp sources/company.hpp sources/constants.hpp
	$(CXX) -c $< -o $@
commandhandler.o : sources/commandhandler.cpp sources/commandhandler.hpp
	$(CXX) -c $< -o $@
main.o : sources/main.cpp sources/exchange.hpp sources/commandhandler.hpp
	$(CXX) -c $< -o $@
.PHONY : all clean
clean:
	rm -f $(FILES) $(EXE)