#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

using namespace std;

enum Combustibil{diesel,benzina,gpl}; 

class Statie {
private:
	const int cod;
	string denumire;
	int nrPompe;
	double* preturi;
	double capacitateRezervor;// max litri
	double combustibilDisponibil;// litri curenti
	Combustibil tip;

public:
	Statie(int _cod) :cod(_cod) {
		this->denumire = "-";
		this->nrPompe = 0;
		this->preturi = nullptr;
		this->capacitateRezervor = 0;
		this->combustibilDisponibil = 0;
		this->tip = diesel;
	}

	Statie(int _cod, string _denumire, int _nrPompe, double* _preturi, double _capacitateRezervor, double _combustibilDisponibil, Combustibil _tip) :cod(_cod) {
		this->denumire = _denumire;
		if (_nrPompe > 0 && _preturi != nullptr) {
			this->nrPompe = _nrPompe;
			this->preturi = new double[this->nrPompe];
			for (int i = 0;i < this->nrPompe;i++) {
				this->preturi[i] = _preturi[i];
			}
		}
		else {
			this->nrPompe = 0;
			this->preturi = nullptr;
		}
		this->capacitateRezervor = _capacitateRezervor;
		this->combustibilDisponibil = _combustibilDisponibil;
		this->tip = _tip;
	}

	Statie(const Statie& s) :cod(s.cod) {
		this->denumire = s.denumire;
		if (s.nrPompe > 0 && s.preturi != nullptr) {
			this->nrPompe = s.nrPompe;
			this->preturi = new double[this->nrPompe];
			for (int i = 0;i < this->nrPompe;i++) {
				this->preturi[i] = s.preturi[i];
			}
		}
		else {
			this->nrPompe = 0;
			this->preturi = nullptr;
		}
		this->capacitateRezervor = s.capacitateRezervor;
		this->combustibilDisponibil = s.combustibilDisponibil;
		this->tip = s.tip;
	}

	Statie& operator=(const Statie& s) {
		if (this != &s) {
			this->denumire = s.denumire;
			if (this->preturi != nullptr) {
				delete[] this->preturi;
				this->preturi = nullptr;
			}
			if (s.nrPompe > 0 && s.preturi != nullptr) {
				this->nrPompe = s.nrPompe;
				this->preturi = new double[this->nrPompe];
				for (int i = 0;i < this->nrPompe;i++) {
					this->preturi[i] = s.preturi[i];
				}
			}
			else {
				this->nrPompe = 0;
				this->preturi = nullptr;
			}
			this->capacitateRezervor = s.capacitateRezervor;
			this->combustibilDisponibil = s.combustibilDisponibil;
			this->tip = s.tip;
		}
		return *this;
		
	}

	~Statie() {
		if (this->preturi != nullptr) {
			delete[] this->preturi;
			this->preturi = nullptr;
		}
	}

	int getNrPompe() {
		return this->nrPompe;
	}

	void setCombustibil(Combustibil c) {
		this->tip = c;
	}




	Statie& operator+=(double x) {
		if (this->combustibilDisponibil + x < this->capacitateRezervor) {
			this->combustibilDisponibil += x;
		}
		return *this;
	}



	Statie& operator-=(double y) {
		if (y < 0) {
			throw exception("Nu se poate scade o cantitate negativa!");
		}
		this->combustibilDisponibil -= y;
		return *this;
	}


	bool operator!() {
		if (!this->combustibilDisponibil) {
			return false;
		}
		else {
			return true;
		}
	}




	friend ostream& operator<<(ostream& out, const Statie& s);

};

ostream& operator<<(ostream& out, const Statie& s) {
	out << "\nCod: " << s.cod;
	out << "\nDenumire statie: " << s.denumire;
	out << "\nNumar pompe: " << s.nrPompe;
	out << "\nPreturi: ";
	for (int i = 0;i < s.nrPompe;i++) {
		out << s.preturi[i] << " ";
	}
	out << "\nCapacitate rezervor: " << s.capacitateRezervor;
	out << "\nCombustibil disponibil: " << s.combustibilDisponibil;
	out << "\nTip combustibil: " << s.tip << endl;

	return out;
}

int main()
{
	Statie s1(1);
	//cout << s1;

	double v[] = { 7.56,7.14,7.33,8.05 };
	Statie s2(2, "Rompetrol", 4, v, 3500, 1500,diesel);
	//cout << s2;

	Statie s3 = s2;
	//cout << s3;

	double y[] = { 6.06,6.54 };
	Statie s4(6, "OMV", 2, y, 1500,1200, gpl);
	cout << s4;

	s1 = s4;
	//cout << s1;

	s1.setCombustibil(benzina);
	//cout << s1;

	//cout << "\n" << s1.getNrPompe();

	s2 += 1000;
	//cout << s2;

	s3 += 2500;
	//cout << s3;

	s3 -= 20.75;
	//cout << s3;

	!s4;

	try {
		s4 -= -50;
		cout << s4;
	}
	catch (exception ex) {
		cout << endl << ex.what();
	}


	try {
		s4 -= 20;
		cout << s4;
	}
	catch (exception ex) {
		cout << endl << ex.what() << endl;
	}
	

	return 0;
}