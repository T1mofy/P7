#include <iostream>
using namespace std;

class Element {
public:
	// *******************************************************************************
	// TODO:	Standardkonstruktor hier definieren
	// *******************************************************************************
	Element (){
		next = nullptr;
		id = 0;
		nachricht = "";
	}

	// *******************************************************************************
	// TODO:	public Membervariablen der Klasse Element hier definieren
	// *******************************************************************************
	int id;
	string nachricht;
	Element* next;
};

// *******************************************************************************
// TODO:	Zeiger anfang auf das erste Element der Liste hier definieren
// *******************************************************************************
Element* anfang = nullptr;

void einfuegen(int id, string nachr) {
	// *******************************************************************************
	// TODO:	Aufgabe 7b.1 - Einfuegen
	// Speicher für das neue Element belegen
	Element* element_neu = new Element();

	// Attribute mit den übergebenen Werten initialisieren
	element_neu->id = id;
	element_neu->nachricht = nachr;
	element_neu->next = nullptr;
	// Fall 1: Liste ist leer
	if (anfang == nullptr) {
		anfang = element_neu;
	}
	

	// Fall 2: Liste nicht leer
	else {
		Element* zeiger = anfang;
		while (zeiger->next != nullptr) {
			zeiger = zeiger->next;
		}
		zeiger->next = element_neu;
	}

	// *******************************************************************************
}

void ausgabe() {
	// *******************************************************************************
	// TODO:	Aufgabe 7b.2 - Ausgabe
	// Hilfszeiger zum Zugriff auf die Elemente der Liste definieren
	Element* zeiger = anfang;

	// Ausgabe in einer Schleife.
	while (zeiger != nullptr) {
		cout << zeiger->id << " nachr: " << zeiger->nachricht << endl;
		zeiger = zeiger->next;
	}
	cout << endl;
	// *******************************************************************************
}

void sortieren() {
	// *******************************************************************************
	// TODO:	Aufgabe 7b.3 - Sortieren, Kommentare ergänzen
	Element* zeiger = anfang; // Hilfszeiger, Zugang auf die Elemente der Liste

	Element* zeiger1 = nullptr; // Zweiter Hilfszeiger für Vergleichszwecke

	if (zeiger != nullptr) // Ist die Liste leer?
	{
		while (zeiger->next != nullptr) // Bis zum letzten Element der Liste
		{
			zeiger1 = zeiger->next; // Zweiter Zeiger zeigt auf das nächste Element
			do
			{
				if (zeiger1->id < zeiger->id) // 2 id yweier Elemente vergleichen
				{
					int temp_id = zeiger1->id; // buffer id zeiger1
					string temp_nachr = zeiger1->nachricht; // buffer Nachricht zeiger1

					zeiger1->id = zeiger->id; // zeiger1 bekommt id von zeiger
					zeiger1->nachricht = zeiger->nachricht; // zeiger1 bekommt Nachricht von zeiger

					zeiger->id = temp_id; // zeiger bekommt id von buffer (zeiger1)
					zeiger->nachricht = temp_nachr; // zeiger bekommt Nachricht von buffer (zeiger1)
				}

				zeiger1 = zeiger1->next;// Nächstes Element für Vergleich

			} while (zeiger1 != nullptr); // zeiger1 bis zum Ende der Liste. Zeiger bleibt auf dem aktuellen Element und wird mit allen folgenden verglichen

			zeiger = zeiger->next; // nächsttes Element bei zeiger
		}
	}
	// *******************************************************************************
}

void dateneingabe_automatisch() {
	// Liste automatisch erzeugen
	for (int i = 0; i < 8; i++)
	{
		einfuegen(i, "Automatischer Eintrag");
	}
}

int suchen(int x) {
	// *******************************************************************************
	// TODO:	Aufgabe 7c.1 - Suchen
	// Implementieren mit dem Algorithmus aus der V-Aufgabe
	Element* zeiger = anfang;
	if (zeiger != nullptr) {
	
		while (zeiger != nullptr) {
			if (zeiger->id == x) {
				cout << "Nachricht von ID (" << x << "): " << zeiger->nachricht << endl;
				return zeiger->id;
			}
			zeiger = zeiger->next;
		}
	}
	else
	{
		cout << "Liste ist leer." << endl;
	}
	return 0;
	// *******************************************************************************
}

void loeschen(int x) {
	// *******************************************************************************
	// TODO:	Aufgabe 7c.2 - Löschen
	Element* zeiger = anfang;
	if (zeiger != nullptr) {
		while (zeiger != nullptr) {
			// Sonderfall: Erstes Element löschen
			if (zeiger->id == x && zeiger == anfang) {
				Element* element_temp = anfang; 
				anfang = anfang->next;
				element_temp->nachricht = "";
				cout << "Nachricht mit ID (" << x << ") wurde geloescht." << endl;
			}
			// Allgemeiner Fall: Element in der Liste löschen
			else if (zeiger->id == x) {
				Element* element_temp = zeiger; 
				zeiger = zeiger->next; 
				element_temp->nachricht = "";
				cout << "Nachricht mit ID (" << x << ") wurde geloescht." << endl;
			}
			zeiger = zeiger->next;
		}
	}
	else {
		cout << "Liste ist leer." << endl;
	}
	// *******************************************************************************
}

int main() {
	int auswahl, id;
	string inhalt;
	int s = 0;

	do {
		cout << "================ Dynamische Listen ================ " << endl;
		cout << "| Waehlen Sie eine Operation aus:                 | " << endl;
		cout << "| 1        -  Automatische Eingabe;               | " << endl;
		cout << "| 2        -  Suche der Nachricht nach ID;        | " << endl;
		cout << "| 3        -  Loeschen der Nachricht nach ID;     | " << endl;
		cout << "| 4        -  Ausgabe;                            | " << endl;
		cout << "| >4       -  Beenden.                            | " << endl;
		cout << "=================================================== " << endl;
		cin >> auswahl;

		switch (auswahl) {
		case 1:
			dateneingabe_automatisch();
			break;

		case 2:
			cout << "ID der Nachricht, die gesucht wird : ";
			cin >> id;
			if (suchen(id) == -1)
				cout << "Nachricht (" << id << ") nicht gefunden." << endl;
			break;

		case 3:
			cout << "ID der Nachricht, die geloescht wird : ";
			cin >> id;
			loeschen(id);
			break;

		case 4:
			sortieren();
			ausgabe();
			break;

		default:
			break;
		}
	} while (auswahl >= 1 && auswahl <= 4);

	system("pause");
	return 0;
}
