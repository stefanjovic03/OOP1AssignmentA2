// --------------------------- MessageConfigParser.cpp ---------------------------
//
// Parst und verwaltet die Message-Konfiguration im Spiel.
// Nachrichten enthalten [INFO]- und [ERROR]-Präfixe und werden aus einer Datei geladen.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#include "MessageConfigParser.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//---------------------------------------------------------------------------------------------------------------------
///
/// Konstruktor: parst die angegebene Message-Konfigurationsdatei.
///
/// @param filePath Pfad zur Message-Konfigurationsdatei
///
//---------------------------------------------------------------------------------------------------------------------
MessageConfigParser::MessageConfigParser(const string &filePath)
{
  parseFile(filePath);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Liest die Konfigurationsdatei ein, prüft die "Magic Line" und speichert Key:Value-Einträge.
///
/// @param filePath Pfad zur Konfigurationsdatei
///
//---------------------------------------------------------------------------------------------------------------------
void MessageConfigParser::parseFile(const string &filePath)
{
  ifstream in(filePath);
  if (!in.is_open())
  {
    throw runtime_error("Could not open message config file: " + filePath);
  }

  // 1) Liest die erste Zeile (Magic Number) und entfernt \r oder Leerzeichen am Ende
  string magic;
  getline(in, magic);
  while (!magic.empty() && (magic.back() == '\r' || magic.back() == ' '))
  {
    magic.pop_back();
  }
  if (magic != "MESSAGE")
  {
    throw runtime_error("Invalid message config magic: " + magic);
  }

  // 2) Liest jede weitere Zeile als KEY:TEXT
  string line;
  while (getline(in, line))
  {
    if (line.empty()) continue;
    auto pos = line.find(':');
    if (pos == string::npos) continue; // überspringt ungültige Zeilen

    // Extrahiere Key und Text
    string key = line.substr(0, pos);
    string text = line.substr(pos + 1);

    // Entfernt evtl. \r vom Ende
    if (!key.empty() && key.back() == '\r') key.pop_back();
    if (!text.empty() && text.back() == '\r') text.pop_back();

    messages[key] = text;
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Prüft, ob ein bestimmter Nachrichtenschlüssel existiert.
///
/// @param key Der zu prüfende Schlüssel
///
/// @return true wenn vorhanden, sonst false
///
//---------------------------------------------------------------------------------------------------------------------
bool MessageConfigParser::contains(const string &key) const
{
  return messages.find(key) != messages.end();
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt den rohen Nachrichtentext (ohne Präfix und Zeilenumbruch) zurück.
///
/// @param key Der Nachrichtenschlüssel
///
/// @return Nachrichtentext als String
///
/// @throws std::out_of_range wenn der Key nicht existiert
///
//---------------------------------------------------------------------------------------------------------------------
string MessageConfigParser::getRaw(const string &key) const
{
  return messages.at(key);
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Ermittelt das Präfix anhand des Keys (z. B. "I_", "E_").
///
/// @param key Nachrichtenschlüssel
///
/// @return Präfix wie "[INFO] ", "[ERROR] " oder leerer String
///
//---------------------------------------------------------------------------------------------------------------------
string MessageConfigParser::getPrefix(const string &key) const
{
  if (key.rfind("I_", 0) == 0) return "[INFO] ";
  if (key.rfind("E_", 0) == 0) return "[ERROR] ";
  return string();
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt die vollständige Nachricht mit Präfix und Zeilenumbruch zurück.
///
/// @param key Nachrichtenschlüssel
///
/// @return Formatierte Nachricht mit Präfix und "\n"
///
//---------------------------------------------------------------------------------------------------------------------
string MessageConfigParser::getMessage(const string &key) const
{
  const auto &raw = getRaw(key);
  return getPrefix(key) + raw + "\n";
}
