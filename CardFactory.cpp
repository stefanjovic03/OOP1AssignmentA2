// --------------------------- CardFactory.cpp ---------------------------
//
// Diese Datei implementiert die Klasse CardFactory, die für das Laden
// und Erzeugen von Karten aus Konfigurationsdateien zuständig ist.
// Unterstützt Creature- und Spell-Karten mit Traits oder Spell-Typen.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// -----------------------------------------------------------------------
#include "CardFactory.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iostream>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

// -------------------------------------------------------------
//
// Wandelt einen Trait-String in das entsprechende Trait-Enum um.
// Unbekannte Traits werden als Warnung ausgegeben und auf Brutal gesetzt.
//
// @param traitStr Textbezeichnung des Traits.
// @return Passender Trait-Wert.
//
// -------------------------------------------------------------
Trait CardFactory::parseTrait(const string &traitStr)
{
  if (traitStr == "Brutal") return Trait::Brutal;
  if (traitStr == "Challenger") return Trait::Challenger;
  if (traitStr == "First Strike") return Trait::FirstStrike;
  if (traitStr == "Haste") return Trait::Haste;
  if (traitStr == "Lifesteal") return Trait::Lifesteal;
  if (traitStr == "Poisoned") return Trait::Poisoned;
  if (traitStr == "Regenerate") return Trait::Regenerate;
  if (traitStr == "Temporary") return Trait::Temporary;
  if (traitStr == "Undying") return Trait::Undying;
  if (traitStr == "Venomous") return Trait::Venomous;

  cerr << "[WARNING] Unknown trait: " << traitStr << endl;
  return Trait::Brutal; // Standardwert bei Fehler
}

// -------------------------------------------------------------
//
// Lädt die Creature-Karten aus creatureCards.txt.
// Zeilen mit '#' oder leerem Inhalt werden übersprungen.
// Karten werden in die creatureCards Map eingefügt.
//
// -------------------------------------------------------------
void CardFactory::loadCreatureCards()
{
  ifstream file("data/creatureCards.txt");
  if (!file.is_open())
  {
    cerr << "Failed to open creatureCards.txt" << endl;
    return;
  }

  string line;
  while (getline(file, line))
  {
    // Kommentare und leere Zeilen überspringen
    if (line.empty() || line[0] == '#') continue;

    stringstream ss(line);
    string id, name, manaStr, atkStr, hpStr, traitsStr;
    getline(ss, id, ';');
    if (id == "ID") continue;
    getline(ss, name, ';');
    getline(ss, manaStr, ';');
    getline(ss, atkStr, ';');
    getline(ss, hpStr, ';');
    getline(ss, traitsStr, ';');

    // Traits in eine Liste parsen
    vector<Trait> baseTraits;
    stringstream tss(traitsStr);
    string traitToken;
    while (getline(tss, traitToken, ','))
    {
      if (!traitToken.empty())
      {
        // Leerzeichen entfernen
        traitToken.erase(0, traitToken.find_first_not_of(" \t\r\n"));
        traitToken.erase(traitToken.find_last_not_of(" \t\r\n") + 1);

        baseTraits.push_back(parseTrait(traitToken));
      }
    }

    // ID in Großbuchstaben umwandeln
    transform(id.begin(), id.end(), id.begin(), ::toupper);

    int manaCost = 0, baseAttack = 0, baseHealth = 0;
    try
    {
      manaCost = stoi(manaStr);
      baseAttack = stoi(atkStr);
      baseHealth = stoi(hpStr);
    }
    catch (const invalid_argument &e)
    {
      cerr << "Invalid number format in line: " << line << endl;
      continue; // Ungültige Zeile überspringen
    } catch (const out_of_range &e)
    {
      cerr << "Number out of range in line: " << line << endl;
      continue; // Ebenfalls überspringen
    }

    // Karte erstellen und speichern
    auto creature = make_shared<CreatureCard>(
      id, name, manaCost, baseAttack, baseHealth, baseTraits
    );


    creatureCards[id] = creature;
  }
}

// -------------------------------------------------------------
//
// Lädt Spell-Karten aus spellCards.txt.
// Jede Karte wird analysiert und der spellCards Map hinzugefügt.
//
// -------------------------------------------------------------
void CardFactory::loadSpellCards()
{
  ifstream file("data/spellCards.txt");
  if (!file.is_open())
  {
    cerr << "Failed to open spellCards.txt" << endl;
    return;
  }

  string line;
  while (getline(file, line))
  {
    if (line.empty() || line[0] == '#') continue;

    stringstream ss(line);
    string id, name, manaStr, spellTypeStr;
    getline(ss, id, ';');
    getline(ss, name, ';');
    getline(ss, manaStr, ';');
    getline(ss, spellTypeStr, ';');

    transform(id.begin(), id.end(), id.begin(), ::toupper);

    // Manakosten behandeln (z. B. X als -1)
    int manaCost = (manaStr == "X" || manaStr == "x") ? -1 : stoi(manaStr);

    // SpellType bestimmen
    SpellType spellType;
    if (spellTypeStr == "General") spellType = SpellType::General;
    else if (spellTypeStr == "Target") spellType = SpellType::Target;
    else if (spellTypeStr == "Graveyard") spellType = SpellType::Graveyard;

    auto spell = make_shared<SpellCard>(id, name, manaCost, spellType);
    spellCards[id] = spell;
  }
}

// -------------------------------------------------------------
//
// Erstellt eine Kopie einer Karte anhand ihrer ID.
// Sucht sowohl bei Creature- als auch Spell-Karten.
//
// @param id Karten-ID (Groß-/Kleinschreibung ignoriert)
// @return Neue Karteninstanz oder nullptr
//
// -------------------------------------------------------------
shared_ptr<Card> CardFactory::createCardByID(const string &id)
{
  string upperId = id;
  transform(upperId.begin(), upperId.end(), upperId.begin(), ::toupper);

  // Suche in Creature-Karten
  if (creatureCards.count(upperId))
  {
    auto basePtr = dynamic_pointer_cast<CreatureCard>(creatureCards[upperId]);
    return make_shared<CreatureCard>(*basePtr);
  }
  // Suche in Spell-Karten
  if (spellCards.count(upperId))
  {
    auto basePtr = dynamic_pointer_cast<SpellCard>(spellCards[upperId]);
    return make_shared<SpellCard>(*basePtr);
  }

  // Wenn nicht gefunden: nullptr zurückgeben
  return nullptr;
}

// -------------------------------------------------------------
//
// Prüft, ob eine Karten-ID gültig ist (Creature oder Spell).
//
// @param id Karten-ID zur Überprüfung.
// @return true, wenn ID vorhanden ist; sonst false.
//
// -------------------------------------------------------------
bool CardFactory::isValidCardID(const std::string &id) const
{
  // ID in Großbuchstaben umwandeln (nicht case-sensitiv)
  string upperId = id;
  transform(upperId.begin(), upperId.end(), upperId.begin(), ::toupper);

  // Prüfung durchführen
  return creatureCards.count(upperId) > 0
         || spellCards.count(upperId) > 0;
}
