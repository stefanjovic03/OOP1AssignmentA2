// --------------------------- Card.hpp ---------------------------
//
// Diese Datei definiert die abstrakte Basisklasse Card und das Enum CardType.
// Sie enthält gemeinsame Eigenschaften und Schnittstellen für alle Kartentypen,
// wie Name, ID, Manakosten sowie virtuelle Methoden zum Drucken und Zurücksetzen.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// -----------------------------------------------------------------

#ifndef CARD_HPP
#define CARD_HPP

#include <string>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//-----------------------------------------------------------------------------
// CardType: bestimmt die Kategorie einer Karte (Creature oder Spell Karte)
//-----------------------------------------------------------------------------
enum class CardType
{
  Creature, // Creature Karten haben Angriffs und Verteidigungswerte
  Spell // Spell Karten einmaliger Effekte
};

//-----------------------------------------------------------------------------
// Card: abstrakte Basisklasse für alle Karten im Spiel
//-----------------------------------------------------------------------------
class Card
{
protected:
  string id; // Eindeutige ID der Karte
  string name; // Anzeigname der Karte
  int manaCost; // Benötigtes Mana
  CardType type; // Kartentyp (CardType)

public:
  // -------------------------------------------------------------
  //
  // Konstruktor für eine Karte.
  //
  // @param id        Eindeutige ID der Karte
  // @param name      Anzeigename der Karte
  // @param manaCost  Benötigtes Mana
  // @param type      Kartentyp (CardType)
  //
  // -------------------------------------------------------------
  Card(const string &id, const string &name, int manaCost, CardType type)
    : id(id)
      , name(name)
      , manaCost(manaCost)
      , type(type)
  {
  }

  // -------------------------------------------------------------
  //
  // Virtueller Destruktor für korrektes Aufräumen bei Vererbung
  //
  // -------------------------------------------------------------
  virtual ~Card() = default;

  // -------------------------------------------------------------
  //
  // Gibt alle relevanten Details der Karte aus.
  // Muss von abgeleiteten Klassen implementiert werden.
  //
  // -------------------------------------------------------------
  virtual void printCardDetails() const = 0;

  // -------------------------------------------------------------
  //
  // Gibt die eindeutige ID der Karte zurück.
  //
  // @return string ID
  //
  // -------------------------------------------------------------
  string getID() const { return id; }

  // -------------------------------------------------------------
  //
  // Gibt den Namen der Karte zurück.
  //
  // @return string name
  //
  // -------------------------------------------------------------
  string getName() const { return name; }

  // -------------------------------------------------------------
  //
  // Gibt die Manakosten der Karte zurück.
  //
  // @return int Manakosten
  //
  // -------------------------------------------------------------
  int getManaCost() const { return manaCost; }

  // -------------------------------------------------------------
  //
  // Gibt den Typ der Karte zurück (Creature oder Spell).
  //
  // @return CardType
  //
  // -------------------------------------------------------------
  CardType getType() const { return type; }

  // -------------------------------------------------------------
  //
  // Setzt veränderbare Werte auf die Ausgangswerte zurück.
  // Muss von abgeleiteten Klassen implementiert werden.
  //
  // -------------------------------------------------------------
  virtual void resetStats() = 0;
};

#endif // CARD_HPP
