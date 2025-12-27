// --------------------------- Zone.hpp ---------------------------
//
// Deklaration der Klasse Zone: stellt eine Zone mit 7 Kartenplätzen dar (z. B. Spielfeld oder Kampfzone),
// die Karten im ASCII-Format anzeigen kann und Einfüge-/Entfernungslogik verwaltet.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#pragma once

#include <vector>
#include <array>
#include <memory>
#include <string>
#include "Card.hpp"

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//---------------------------------------------------------------------------------------------------------------------
///
/// Stellt eine Zone mit 7 Plätzen dar (z. B. Spielfeld oder Kampfzone), in der Karten gehalten und angezeigt werden.
/// Jede Zone wird durch ein einzelnes Zeichen identifiziert (z. B. 'F' oder 'B'), das als Randzeichen verwendet wird.
/// Unterstützt das Einfügen, Entfernen, Anzeigen und Abfragen von Karten.
///
//---------------------------------------------------------------------------------------------------------------------
class Zone
{
public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Erstellt eine Zone mit einem Zeichen für die ASCII-Ränder.
  ///
  /// @param marker Einzelnes Zeichen für den linken/rechten Rand der Zone (z. B. 'F' oder 'B')
  ///
  //---------------------------------------------------------------------------------------------------------------------
  explicit Zone(char marker);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Fügt eine Karte in einen bestimmten Slot ein oder überschreibt sie (Index 0–6).
  ///
  /// @param index Slot-Index ab 0
  /// @param card Shared Pointer auf die Karte; nullptr leert den Slot
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void addCard(int index, shared_ptr<Card> card);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Entfernt eine Karte aus dem angegebenen Slot.
  ///
  /// @param index Slot-Index ab 0
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void removeCard(int index);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Leert die gesamte Zone, indem alle Karten entfernt werden.
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void clear();

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die Zone als ASCII-Grafik mit 4 Zeilen aus.
  ///
  /// - Jeder Slot ist 9 Zeichen breit
  /// - Zwischen den Slots befinden sich 3 Leerzeichen
  /// - Die Ränder der Zone sind mit zoneChar markiert
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void printZone() const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt einen rohen Zeiger auf die Karte im angegebenen Slot zurück.
  ///
  /// @param index Slot-Index ab 0
  ///
  /// @return Zeiger auf die Karte, falls vorhanden; sonst nullptr
  ///
  //---------------------------------------------------------------------------------------------------------------------
  Card *getCard(int index) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Entfernt eine Karte aus dem Slot und überträgt den Besitz.
  ///
  /// @param index Slot-Index ab 0
  ///
  /// @return Shared Pointer auf die Karte oder nullptr, wenn leer
  ///
  //---------------------------------------------------------------------------------------------------------------------
  shared_ptr<Card> extractCard(int index);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prüft, ob ein benannter Slot (z. B. "F3") aktuell belegt ist.
  ///
  /// @param slot String-Label des Slots (muss aus zoneChar + [1–7] bestehen)
  ///
  /// @return true, wenn der Slot gültig und belegt ist; sonst false
  ///
  //---------------------------------------------------------------------------------------------------------------------
  bool isOccupied(const std::string &slot) const;

private:
  char zoneChar; // Randzeichen am Anfang/Ende jeder Zeile
  vector<shared_ptr<Card> > slots; // Genau 7 Kartenzeiger (können nullptr sein)
};
