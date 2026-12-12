PA5: CityGraph.o EmergencyHeap.o main.o
	g++ CityGraph.o EmergencyHeap.o main.o -o PA5

main.o : main.cpp CityGraph.h Emergency.h EmergencyHeap.h Route.h
	g++ -c main.cpp

EmergencyHeap.o : EmergencyHeap.cpp EmergencyHeap.h Emergency.h
	g++ -c EmergencyHeap.cpp

CityGraph.o : CityGraph.cpp CityGraph.h Route.h
	g++ -c CityGraph.cpp

clean: 
	rm -f *.o PA5