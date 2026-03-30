import <iostream>;
import <locale>;
import <string>;

class ClimateController;	//YOU MUST USE IT BEFORE USING "friend ClimateController;"

class Sensor {
	//private atributes "private:" is not needed because Class have by deafult private elements.
	const int id;
	double value;
	mutable int accessCount;


	public:
		//rules while you're creating constructor: don't forget using "{}" at the end of the code line.
		//also id(_id) means you give value from "_id" to "id" (or s.id to id like belove in the code).
		
		Sensor(const int _id, double _value) : id(_id), value(_value), accessCount(0) {}
		Sensor() : Sensor(0, 0.0){}
		Sensor(const Sensor& s) :  id(s.id), value(s.value), accessCount(s.accessCount) {}
		~Sensor() { std::cout << "Usuwanie konstruktora o ID: " << id << std::endl; }

		double getValue() const { ++accessCount; return value; }
		void setValue(double _value) { value = _value; }
		int getChecks() const { return accessCount; }

		friend ClimateController;

};


class ClimateController {

	std::string roomName;
	Sensor ambientSensor;
	const Sensor& referenceSensor;

	class DiagnosticLog {
		public:
			void printLog(const std::string& message) {
				std::cout << "[Diagnostic Log]: " << message << std::endl;
			}
	};
	public:	//I can get elements from private section because of "friend ClimateController;" in class Sensor.
		ClimateController(const std::string _roomName, const int _ambientID, const double _ambientIni, const Sensor& _reference) :
			roomName(_roomName), 
			ambientSensor(_ambientID, _ambientIni), 
			referenceSensor(_reference) {}

		void compareWithBenchmark() const {
			DiagnosticLog log;
			auto local = ambientSensor.getValue();		//{ ++accessCount; return value; }
			auto ref = referenceSensor.getValue();		//{ ++accessCount; return value; }			
			const auto diff = local - ref;

			std::cout << "Pokój \"" << roomName
				<< "\": różnica temperatur (lokalna - wzorcowa) = "
				<< diff << "°C\n";
			log.printLog("Wykonano porównanie z czujnikiem wzorcowym.");
		}

		void calibrate(double offset){
			DiagnosticLog log;
			ambientSensor.value += offset;
			log.printLog("Skalibrowano czujnik lokalny o offset = " + std::to_string(offset));	//import <string> required for std::to_string
		}
		const Sensor& getInternalSensor() const { return ambientSensor; }
};

	
void emergencyAlert(const Sensor& s) {
	const auto t = s.getValue(); // const + auto
	if (t > 40.0) {
		std::cout << "!!! ALARM: Temperatura przekracza 40°C: " << t << "°C\n";
	}
	else {
		std::cout << "Temperatura bezpieczna: " << t << "°C\n";
	}
}




int main(void) 
{
	setlocale(0, "Polish");
	Sensor s1(1,25);	//creating s1 object
	Sensor s2(s1);		//copying s1 into s2 object by constructor
	
	std::cout << "Podaj nazwę pokoju: ";
	std::string id_room;
	std::getline(std::cin >> std::ws, id_room);
	
	ClimateController c1(id_room, 2, 41.0, s1);		//s1 is a reference, that's mean the value can be changed.
	c1.compareWithBenchmark();
	decltype(auto) actual = c1.getInternalSensor().getValue();	

	std::cout << "Aktualna temperatura wewnątrz (decltype): " << actual << "°C" << std::endl;

	emergencyAlert(c1.getInternalSensor());

	std::cout << "Liczba odczytów z czujnika lokalnego: "
		<< c1.getInternalSensor().getChecks() << "\n";
	
	return 0;
}