// --------------------------- Zone.cpp ---------------------------
//
// Implementierung der Klasse Zone, die eine Zone mit 7 Feldern auf dem Spielfeld verwaltet.
// Wird verwendet für Field- und Battle-Zonen.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#include "Zone.hpp"
#include "Card.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//---------------------------------------------------------------------------------------------------------------------
///
/// Konstruktor: Erstellt eine Zone mit 7 Slots und einem Marker-Zeichen.
///
/// @param marker Zeichen zur Kennzeichnung der Zone (z. B. 'F' für Field, 'B' für Battle)
///
//---------------------------------------------------------------------------------------------------------------------
Zone::Zone(char marker)
  : zoneChar(marker)
    , slots(7, nullptr)
{
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Fügt eine Karte in den angegebenen Slot ein (Index von 0 bis 6).
///
/// @param index Slot-Index
/// @param card Gemeinsamer Zeiger auf die einzufügende Karte
///
//---------------------------------------------------------------------------------------------------------------------
void Zone::addCard(int index, shared_ptr<Card> card)
{
  if (index >= 0 && index < static_cast<int>(slots.size()))
  {
    slots[index] = card;
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Entfernt die Karte aus dem angegebenen Slot (setzt auf nullptr).
///
/// @param index Slot-Index (0–6)
///
//---------------------------------------------------------------------------------------------------------------------
void Zone::removeCard(int index)
{
  if (index >= 0 && index < static_cast<int>(slots.size()))
  {
    slots[index] = nullptr;
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Leert die gesamte Zone (alle Karten werden entfernt).
///
//---------------------------------------------------------------------------------------------------------------------
void Zone::clear()
{
  fill(slots.begin(), slots.end(), nullptr);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine ASCII-Darstellung der Zone mit 7 Slots nebeneinander aus.
/// Jede Karte verwendet dabei ihre eigene `printCardDetails()` Darstellung.
///
//---------------------------------------------------------------------------------------------------------------------
void Zone::printZone() const
{
  const string gap = "   "; // 3 Leerzeichen Abstand
  const int cellWidth = 9;
  const string blank(cellWidth, ' ');

  // Bereite 4 Zeilen Text für jeden der 7 Slots vor
  vector<array<string, 4> > art(7);
  for (int i = 0; i < 7; ++i)
  {
    if (slots[i])
    {
      // Zeichne die Karte mit printCardDetails() als ASCII-Art
      ostringstream oss;
      auto *oldBuf = cout.rdbuf(oss.rdbuf());
      slots[i]->printCardDetails();
      cout.rdbuf(oldBuf);

      // In nicht-leere Zeilen aufteilen
      vector<string> lines;
      istringstream ls(oss.str());
      for (string ln; getline(ls, ln);)
      {
        if (!ln.empty()) lines.push_back(ln);
      }

      // Jede Zeile linksbündig auf cellWidth-Länge bringen
      for (int r = 0; r < 4; ++r)
      {
        if (r < static_cast<int>(lines.size()))
        {
          const string &ln = lines[r];
          art[i][r] = ln + string(cellWidth - ln.size(), ' ');
        }
        else
        {
          art[i][r] = blank;
        }
      }
    }
    else
    {
      // Leerer Slot: gesamte Zelle mit Leerzeichen füllen
      for (int r = 0; r < 4; ++r)
      {
        art[i][r] = blank;
      }
    }
  }

  // Jetzt jede der 4 Zeilen ausgeben
  for (int row = 0; row < 4; ++row)
  {
    // Linker Marker + Abstand
    cout << zoneChar << gap;
    // Erstes Feld
    cout << art[0][row];
    // Weitere Felder (jeweils mit Abstand davor)
    for (int i = 1; i < 7; ++i)
    {
      cout << gap << art[i][row];
    }
    // Abschließender Abstand + Marker, dann Zeilenumbruch
    cout << gap << zoneChar << "\n";
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Prüft, ob ein bestimmter Slot (z. B. "F1", "B3") belegt ist.
///
/// @param slot Slot-String mit Zonenzeichen und Nummer
///
/// @return true, wenn Slot existiert und eine Karte enthält, sonst false
///
//---------------------------------------------------------------------------------------------------------------------
bool Zone::isOccupied(const std::string &slot) const
{
  if (slot.length() != 2 || slot[0] != zoneChar)
  {
    return false; // falsche Zone oder ungültiges Format
  }

  int index = slot[1] - '1';
  if (index < 0 || index >= 7)
  {
    return false; // außerhalb des gültigen Bereichs
  }

  return slots[index] != nullptr;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt einen rohen Zeiger auf die Karte an der angegebenen Position zurück.
///
/// @param index Slot-Index (0-basiert)
///
/// @return Kartenzeiger oder nullptr
///
//---------------------------------------------------------------------------------------------------------------------
Card *Zone::getCard(int index) const
{
  if (index >= 0 && index < static_cast<int>(slots.size()))
  {
    return slots[index].get();
  }
  return nullptr;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Entnimmt eine Karte aus dem Slot und gibt die Kontrolle zurück.
///
/// @param index Slot-Index (0-basiert)
///
/// @return Shared Pointer auf die Karte oder nullptr
///
//---------------------------------------------------------------------------------------------------------------------
shared_ptr<Card> Zone::extractCard(int index)
{
  if (index >= 0 && index < static_cast<int>(slots.size()))
  {
    auto card = slots[index];
    slots[index] = nullptr;
    return card;
  }
  return nullptr;
}
