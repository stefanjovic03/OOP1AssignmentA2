// --------------------------- MessageConfigParser.hpp ---------------------------
//
// Parst eine MESSAGE-Konfigurationsdatei und bietet Zugriff auf gespeicherte Nachrichten.
// Jede Nachricht hat einen Schlüssel (I_, E_ oder D_) und wird entsprechend formatiert.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#pragma once

#include <string>
#include <unordered_map>

using namespace std; // zur besseren Lesbarkeit Symbole aus std übernehmen

//---------------------------------------------------------------------------------------------------------------------
///
/// Klasse zum Parsen und Abrufen von formatierten Nachrichten aus einer Konfigurationsdatei.
/// Unterstützt [INFO]-, [ERROR]- und beschreibende Nachrichten.
///
/// Die Datei muss:
///  - Mit "MESSAGE" beginnen
///  - Zeilen im Format KEY:TEXT enthalten
///
/// Schlüsseltypen:
///  - I_<KEY> → Info-Nachricht → wird mit "[INFO] " ausgegeben
///  - E_<KEY> → Fehlernachricht → wird mit "[ERROR] " ausgegeben
///  - D_<KEY> → Beschreibung → ohne Präfix
///
//---------------------------------------------------------------------------------------------------------------------
class MessageConfigParser
{
public:
  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Konstruktor: parst die übergebene MESSAGE-Datei.
  ///
  /// @param filePath Pfad zur MESSAGE-Konfigurationsdatei
  ///
  /// @throws runtime_error wenn Datei fehlt oder ungültig ist
  ///
  //---------------------------------------------------------------------------------------------------------------------
  MessageConfigParser(const string &filePath);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Prüft, ob ein bestimmter Schlüssel vorhanden ist.
  ///
  /// @param key Nachrichtenschlüssel (z. B. "I_WELCOME")
  ///
  /// @return true wenn vorhanden, sonst false
  ///
  //---------------------------------------------------------------------------------------------------------------------
  bool contains(const string &key) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt den reinen Nachrichtentext zurück (ohne Präfix oder Zeilenumbruch).
  ///
  /// @param key Nachrichtenschlüssel
  ///
  /// @return Unformatierter Nachrichtentext
  ///
  /// @throws std::out_of_range wenn Schlüssel nicht gefunden wird
  ///
  //---------------------------------------------------------------------------------------------------------------------
  string getRaw(const string &key) const;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Gibt die vollständige formatierte Nachricht zurück (mit Präfix und Zeilenumbruch).
  ///
  /// @param key Nachrichtenschlüssel
  ///
  /// @return Formatierte Nachricht mit Präfix und "\n"
  ///
  /// @throws std::out_of_range wenn Schlüssel nicht gefunden wird
  ///
  //---------------------------------------------------------------------------------------------------------------------
  string getMessage(const string &key) const;

private:
  // Speichert KEY → TEXT-Mappings
  unordered_map<string, string> messages;

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Lädt und parst die Datei in eine interne Map.
  ///
  /// @param filePath Pfad zur Datei
  ///
  /// @throws runtime_error bei Datei- oder Formatfehlern
  ///
  //---------------------------------------------------------------------------------------------------------------------
  void parseFile(const string &filePath);

  //---------------------------------------------------------------------------------------------------------------------
  ///
  /// Bestimmt das Präfix der Nachricht basierend auf dem Schlüssel.
  ///
  /// @param key Nachrichtenschlüssel
  ///
  /// @return Präfix-String: "[INFO] ", "[ERROR] ", oder "" wenn beschreibend
  ///
  //---------------------------------------------------------------------------------------------------------------------
  string getPrefix(const string &key) const;
};
