// --------------------------- CardFactory.hpp ---------------------------
//
// Diese Datei deklariert die Klasse CardFactory. Sie ist zuständig für das
// Laden und Erstellen von Karten aus Konfigurationsdateien.
// Es werden sowohl Creature- als auch Spell-Karten verwaltet.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// -----------------------------------------------------------------------
#pragma once

#include <string>
#include <map>
#include <memory>
#include <vector>
#include "Card.hpp"
#include "CreatureCard.hpp"
#include "SpellCard.hpp"

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

// -------------------------------------------------------------
// CardFactory: lädt Karten-Vorlagen und erstellt neue Karten-Objekte über ID
// -------------------------------------------------------------
class CardFactory
{
private:
  // -------------------------------------------------------------
  // Maps zur Speicherung von Karten-Vorlagen (nach Großbuchstaben-ID)
  // -------------------------------------------------------------
  map<string, shared_ptr<Card> > creatureCards; // Creature-Karten
  map<string, shared_ptr<Card> > spellCards; // Spell-Karten

  //
  // Wandelt einen Trait-Text in das passende Trait-Enum um.
  //
  // @param traitStr Text für Trait
  // @return Trait-Enum
  //
  // -------------------------------------------------------------
  Trait parseTrait(const string &traitStr);

public:
  // -------------------------------------------------------------
  //
  // Lädt alle Creature-Karten aus einer Konfigurationsdatei in die Map.
  // Erwartetes Format: ID;Name;ManaCost;BaseAttack;BaseHealth;Traits
  //
  // -------------------------------------------------------------
  void loadCreatureCards();

  // -------------------------------------------------------------
  //
  // Lädt alle Spell-Karten aus einer Konfigurationsdatei in die Map.
  // Erwartetes Format: ID;Name;ManaCost;SpellType
  //
  // -------------------------------------------------------------
  void loadSpellCards();

  // -------------------------------------------------------------
  //
  // Erstellt eine neue Karte anhand der übergebenen ID.
  // Sucht case-insensitiv und gibt eine Kopie der Vorlage zurück.
  //
  // @param id Karten-ID (z. B. "ZMBFY")
  // @return shared_ptr<Card>, wenn gefunden; sonst nullptr
  //
  // -------------------------------------------------------------
  shared_ptr<Card> createCardByID(const string &id);

  // -------------------------------------------------------------
  //
  // Prüft, ob eine Karten-ID gültig ist (in einer der Maps vorhanden).
  //
  // @param id Karten-ID
  // @return true, wenn gültig; sonst false
  //
  // -------------------------------------------------------------
  bool isValidCardID(const std::string &id) const;
};
