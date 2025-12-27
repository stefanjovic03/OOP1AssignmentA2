// --------------------------- CommandHandler.cpp ---------------------------
//
// Diese Datei implementiert die Klasse CommandHandler, die alle
// Spielbefehle verarbeitet. Sie kümmert sich um das Einlesen,
// Prüfen und Ausführen von Befehlen wie Karten spielen,
// Runde beenden oder Spielfeld anzeigen.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// --------------------------------------------------------------------------
#include "CommandHandler.hpp"
#include "CreatureCard.hpp"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <regex>

using namespace std; // zur besseren Lesbarkeit

// Zentrale Methode zur Verarbeitung von Befehlen
bool CommandHandler::process(const std::string &rawInput, Game &game)
{
  // 1) Entfernt Leerzeichen am Anfang und Ende (inkl. Tabs und Zeilenumbrüche)
  string input = rawInput;
  input.erase(0, input.find_first_not_of(" \t\r\n"));
  input.erase(input.find_last_not_of(" \t\r\n") + 1);

  // 2) Wandelt Eingabe in Kleinbuchstaben um (für Vergleich), aber behält Original für IDs
  string lowered = input;
  transform(lowered.begin(), lowered.end(), lowered.begin(), ::tolower);

  if (lowered.rfind("quit", 0) == 0) return handleQuit(input, game);
  if (lowered.rfind("done", 0) == 0) return handleDone(input, game);
  if (lowered.rfind("info", 0) == 0) return handleInfo(input, game);
  if (lowered.rfind("help", 0) == 0) return handleHelp(input, game);
  if (lowered.rfind("board", 0) == 0) return handleBoard(input, game);
  if (lowered.rfind("status", 0) == 0) return handleStatus(input, game);
  if (lowered.rfind("graveyard", 0) == 0) return handleGraveyard(input, game);
  if (lowered.rfind("creature", 0) == 0) return handleCreature(input, game);
  if (lowered.rfind("battle", 0) == 0) return handleBattle(input, game);
  if (lowered.rfind("hand", 0) == 0) return handleHand(input, game);
  if (lowered.rfind("redraw", 0) == 0) return handleRedraw(input, game);
  if (lowered.rfind("spell", 0) == 0) return handleSpell(input, game);
  if (lowered.rfind("remove-trait", 0) == 0) return handleRemoveTrait(input, game);

  return printUnknownCommand(input, game); // Wenn der eingegebene Befehl nicht mit den oben genannten Befehlen übereinstimmt, wird printUnknownCommand() aufgerufen
}

// Verarbeitet den Befehl "quit"
bool CommandHandler::handleQuit(const std::string &input, Game &game)
{
  string trimmed = input.substr(4);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos) // Prüfen wir, ob der Benutzer mehr als den zulässigen Befehl eingegeben hat (z. B. „done xyz“ oder „help something“)
                                                           // und gibt in diesem Fall einen Fehler zurück.
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT"); // Wenn es zu viele Parameter gibt, wird der Fehler E_INVALID_PARAM_COUNT ausgegeben
    return true;
  }
  return false; // Andernfalls wird „false“ zurückgegeben, wodurch das Spiel in main() abgebrochen wird
}

// Verarbeitet den Befehl "done"
bool CommandHandler::handleDone(const std::string &input, Game &game)
{
  string trimmed = input.substr(4);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }
  game.doneCounter++; // Zähl, wie viele Spieler ihren Zug abgeschlossen haben (1 oder 2)
  Player &currentPlayer = game.getCurrentPlayer();
  Zone &battleZone = (currentPlayer.getId() == 1)
                       ? game.getBoard().attackerField()
                       : game.getBoard().defenderField();

  // Effekt Regenerate (ungerade Runden)
  if (game.getCurrentRound() % 2 == 1)
  {
    for (int i = 0; i < 7; ++i)
    {
      Card *card = battleZone.getCard(i); // Scannt die BattleZone des aktuellen Spielers
      CreatureCard *creature = dynamic_cast<CreatureCard *>(card);
      if (creature &&
          creature->hasTrait(Trait::Regenerate) && // Wenn die Karte über Trait::Regenerate verfügt und 
          creature->getHealth() < creature->getBaseHP()) // und verlorene Gesundheit
      {
        creature->setHealth(creature->getBaseHP()); // stellt die Grundgesundheit wieder her.
        std::cout << game.getMessages().getMessage("I_REGENERATE"); // Und dann druckt es I_REGENERATE
      }
    }
  }

  // Effekt Poisoned
  for (int i = 0; i < 7; ++i)
  {
    Card *card = battleZone.getCard(i);
    CreatureCard *creature = dynamic_cast<CreatureCard *>(card);
    if (creature && creature->hasTrait(Trait::Poisoned)) // Wählt alle Karten mit Trait::Poisoned aus
    {
      creature->decreaseHealth(1); // Reduziert die Gesundheit um 1
      std::cout << game.getMessages().getMessage("I_POISONED"); // Druckt es I_POISONED
      if (creature->getHealth() <= 0) // Falls die Karte tot ist
      {
        shared_ptr<Card> dead = battleZone.extractCard(i); // entfernt es vom Brett
        currentPlayer.addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(dead)); // und schickt es zum Graveyard
      }
    }
  }
  if (game.doneCounter == 2) // Wenn beiden Spieler fertig sind:
  {
    game.initRound(); // zeichnet ein Brett
    game.processBattlePhase();
    if (game.isGameOver()) return false;
    game.incrementRound(); // erhöht sich um eine Runde, d.h. eine neue Runde beginnt
    if (game.isGameOver()) return false;
    game.updateRolesForNewRound(); // Rollentausch in der nächsten Runde
    game.printRoundHeader();
    game.initRound();
    game.doneCounter = 0;
  }
  else // Wenn nur ein Spieler fertig ist:
  {
    game.initRound();
    game.switchPlayer(); // und die Spieler wechseln sich
  }
  return !game.isGameOver();
}

// Handles "Info" -Befehl
bool CommandHandler::handleInfo(const std::string &input, Game &game)
{
  vector<string> parts;
  stringstream ss(input); // Parsen der Eingabe
  string word;
  while (ss >> word) parts.push_back(word);

  if (parts.size() != 2) // Wenn zwei Parameter nicht korrekt sind (z. B. info BATBAT)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT"); // wird ein Fehler gedruckt
    return true;
  }

  string cardId = parts[1];
  transform(cardId.begin(), cardId.end(), cardId.begin(), ::toupper); // Die Karten-ID wird auf Großbuchstaben normalisiert

  auto card = game.getCardFactory().createCardByID(cardId);
  if (!card)
  {
    std::cout << game.getMessages().getMessage("E_INVALID_CARD"); // Falls nicht gefunden ➝ druckt E_INVALID_CARD
    return true;
  }

  std::cout << game.getMessages().getMessage("D_BORDER_INFO"); // der INFO-Nachrichtenkopf wird geschrieben
  if (card->getType() == CardType::Creature) // Wenn es eine Creature ist:
  {
    auto creature = dynamic_cast<CreatureCard *>(card.get());
    std::cout << creature->getName() << " [" << creature->getID() << "] (" // Druckt Name, ID, Manakosten
        << creature->getManaCost() << " mana)" << std::endl;
    std::cout << "Type: Creature\n";
    std::cout << "Base Attack: " << creature->getBaseATK() << std::endl; // Druck Basisangriff und
    std::cout << "Base Health: " << creature->getBaseHP() << std::endl; // Gesundheit aus
    const auto &baseTraits = creature->getBaseTraits();
    std::cout << "Base Traits: "; // Zeigt alle grundlegenden Traits an, wenn sie existieren
    if (baseTraits.empty())
    {
      std::cout << "-\n";
    }
    else
    {
      for (size_t i = 0; i < baseTraits.size(); ++i)
      {
        std::cout << (i ? ", " : "") << traitToString(baseTraits[i]); // Traits werden mit traitToString in String übersetzt
      }
      std::cout << "\n";
    }
  }
  else if (card->getType() == CardType::Spell) // // Wenn es eine Spell Karte ist:
  {
    int cost = card->getManaCost();
    std::string costDisplay = (cost >= 0) ? std::to_string(cost) : "XX";
    std::cout << card->getName() << " [" << card->getID() << "] (" // // Druckt Name, ID, Manakosten
        << costDisplay << " mana)" << std::endl;
    std::cout << "Type: Spell\n";
    std::string effectKey = "D_" + card->getID(); // Der Effekt wird mit dem Schlüssel D_<ID> aus MessageConfig gesucht.
    std::cout << "Effect: " << game.getMessages().getMessage(effectKey);
  }
  std::cout << game.getMessages().getMessage("D_BORDER_D"); //  Es schließt mit der unteren Grenze ab.
  return true;
}

// Handles "Hilfe" -Befehl
bool CommandHandler::handleHelp(const std::string &input, Game &game)
{
  string trimmed = input.substr(4);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT"); // Wenn der Benutzer z.B. help xyz eingibt, wird diese Fehlermeldung gedruckt
    return true;
  }
  // Druckt einen festen Text mit allen verfügbaren Befehlen

  cout << R"(=== Commands ============================================================================
- help
    Prints this help text.

- quit
    Terminates the game.

- battle <FIELD_SLOT> <BATTLE_SLOT>
    Moves a creature from a Field Zone slot into a Battle Zone slot.
    <FIELD_SLOT>: Current slot of the creature (F1, ..., F7)
    <BATTLE_SLOT>: Battle slot for the creature (B1, ..., B7)

- board
    Toggles the board printing.

- creature <HAND_CARD_ID> <FIELD_SLOT>
    Places a creature from your hand into a Field Zone slot.
    <HAND_CARD_ID>: The ID of the creature card in your hand
    <FIELD_SLOT>: The Field Zone slot to place the creature in

- done
    Ends your turn for this round.

- graveyard
    Prints all the cards in your graveyard.

- hand
    Prints your hand cards.

- info <CARD_ID>
    Prints card information.
    <CARD_ID>: The ID of the card to be inspected

- redraw
    Discards all hand cards and draws the same amount minus one from your deck.

- spell <HAND_CARD_ID> [<TARGET_SLOT>|<GRAVEYARD_CARD_ID>]
    Casts a spell from your hand.
    <HAND_CARD_ID>: The ID of the spell in your hand
    <TARGET_SLOT>: The slot to target with a target spell
    <GRAVEYARD_CARD_ID>: The ID of a card in the graveyard to cast a graveyard spell on

- status
    Prints general information about both players.

=========================================================================================
)";
  return true;
}

// Handles "Board" -Befehl
bool CommandHandler::handleBoard(const std::string &input, Game &game)
{
  string trimmed = input.substr(5);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }

  bool wasOn = game.isBoardPrinting(); // Ändert den Anzeigezustand des Boards (an ↔ aus)
  game.setBoardPrinting(!wasOn);
  if (!wasOn) // Wenn es gerade eingeschaltet war, zeichnet es sofor das Brett:
  {
    game.printBoard();
  }
  return true;
}

// Handles "Status" -Befehl
bool CommandHandler::handleStatus(const std::string &input, Game &game)
{
  string trimmed = input.substr(6);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }
  const Player &p1 = game.getPlayer1();
  const Player &p2 = game.getPlayer2();
  bool p1IsAttacker = (&p1 == &game.getAttacker()); // Ruft beide Spieler ab und prüft, wer Angreifer/Verteidiger ist:
  bool p2IsAttacker = (&p2 == &game.getAttacker());
  cout << game.getMessages().getMessage("D_BORDER_STATUS"); {
    auto &p = game.getPlayer1(); // Druckt grundlegende Informationen für jeden Spieler
    cout << "Player " << p.getId() << "\n"
        << "Role: " << (p1IsAttacker ? "Attacker" : "Defender") << "\n"
        << "Health: " << p.getHealth() << "\n"
        << "Mana: " << p.getMana()
        << " / " << p.getManaPoolSize() << "\n"
        << "Remaining Deck: "
        << p.getDeckRemaining() << " card(s)\n"
        << "Graveyard Size: "
        << p.getGraveyard().size() << " card(s)\n";
  }
  cout << game.getMessages().getMessage("D_BORDER_C"); {
    auto &p = game.getPlayer2();
    cout << "Player " << p.getId() << "\n"
        << "Role: " << (p2IsAttacker ? "Attacker" : "Defender") << "\n"
        << "Health: " << p.getHealth() << "\n"
        << "Mana: " << p.getMana()
        << " / " << p.getManaPoolSize() << "\n"
        << "Remaining Deck: "
        << p.getDeckRemaining() << " card(s)\n"
        << "Graveyard Size: "
        << p.getGraveyard().size() << " card(s)\n";
  }
  cout << game.getMessages().getMessage("D_BORDER_D");
  return true;
}

// Handles "Graveyard" -Befehl
bool CommandHandler::handleGraveyard(const std::string &input, Game &game)
{
  string trimmed = input.substr(9);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }
  Player &player = game.getCurrentPlayer(); // Ruft den aktuellen Spieler ab.
  cout << game.getMessages().getMessage("D_BORDER_GRAVEYARD");
  const auto &graveyard = player.getGraveyard(); // Zugang zum Graveyard
  if (!graveyard.empty()) // Wenn der Graveyard leer ist, wird der Ausdruck übersprungen.
  {
    for (auto it = graveyard.rbegin(); it != graveyard.rend(); ++it) // rbegin() und rend() werden verwendet, um die zuletzt gespielten Karten zuerst anzuzeigen
    {
      CreatureCard *card = it->get(); // it ist reverse_iterator zum shared_ptr<CreatureCard>. Wir erhalten einen einfachen Zeiger auf ein CreatureCard-Objekt, das wir zum Drucken verwenden können.
      cout << card->getID() << " | " << card->getName() << "\n"; // Druckt die Kennung und den Namen der Creatur aus dem Graveyard.
    }
  }
  cout << game.getMessages().getMessage("D_BORDER_D");
  return true;
}

// Handles "Creature" -Befehl
bool CommandHandler::handleCreature(const std::string &input, Game &game)
{
  vector<string> parts;
  size_t pos = 0;
  string token;
  string rest = input;
  while ((pos = rest.find(' ')) != string::npos) // Diese Schleife analysiert die Eingabe manuell und fügt die Teile in Teile ein
                                                // "creature BATBAT F3" → parts = ["creature", "BATBAT", "F3"]
  {
    token = rest.substr(0, pos);
    if (!token.empty()) parts.push_back(token);
    rest.erase(0, pos + 1);
  }
  if (!rest.empty()) parts.push_back(rest);

  if (parts.size() != 3)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }
  string cardId = parts[1];
  string fieldSlot = parts[2];
  transform(cardId.begin(), cardId.end(), cardId.begin(), ::toupper); // Wandelt beide Argumente aus Konsistenzgründen
  transform(fieldSlot.begin(), fieldSlot.end(), fieldSlot.begin(), ::toupper); // in Großbuchstaben um

  if (!game.getCardFactory().isValidCardID(cardId)) // Existiert diese Karte überhaupt?
  {
    cout << game.getMessages().getMessage("E_INVALID_CARD");
    return true;
  }
  if (fieldSlot.size() != 2 || (fieldSlot[0] != 'F' && fieldSlot[0] != 'B') || fieldSlot[1] < '1' || fieldSlot[1] > '7') // Ist der Slot gültig? (F1–F7)
  {
    cout << game.getMessages().getMessage("E_INVALID_SLOT");
    return true;
  }
  Card *card = game.getCurrentPlayer().findCardInHandById(cardId); // Ist diese Karte in Ihrer Hand?
  if (!card)
  {
    cout << game.getMessages().getMessage("E_NOT_IN_HAND");
    return true;
  }
  if (card->getType() != CardType::Creature) // Ist es eine Creature Karte?
  {
    cout << game.getMessages().getMessage("E_NOT_CREATURE");
    return true;
  }
  if (fieldSlot[0] != 'F') // Befindet sich die Karte in der Fieldzone?
  {
    cout << game.getMessages().getMessage("E_NOT_IN_FIELD");
    return true;
  }
  int playerId = game.getCurrentPlayer().getId();
  if (game.getBoard().isFieldSlotOccupied(playerId, fieldSlot)) // Ist der Slot in der Fieldzone frei?
  {
    cout << game.getMessages().getMessage("E_FIELD_OCCUPIED");
    return true;
  }
  int manaCost = card->getManaCost();
  if (manaCost > game.getCurrentPlayer().getMana()) // Hat der Spieler genug Mana?
  {
    cout << game.getMessages().getMessage("E_NOT_ENOUGH_MANA");
    return true;
  }
  game.getCurrentPlayer().disableRedraw(); // Es deaktiviert redraw(), weil der Spieler eine Aktion ausgeführt hat
  Player &player = game.getCurrentPlayer();
  player.subtractMana(manaCost); // Entfernt die erforderliche Menge Mana
  std::shared_ptr<Card> creaturePtr = player.extractCardFromHand(card); // Entfernt eine Karte aus der Hand und erstellt einen shared_ptr
  CreatureCard *creature = dynamic_cast<CreatureCard *>(creaturePtr.get()); // Konvertiert dynamisch einen Zeiger in eine CreatureCard*
  creature->resetStats(); // Setzt Angriff und Gesundheit zurück (Basiswerte)
  int index = fieldSlot[1] - '1';
  creature->setSummonedRound(game.getCurrentRound()); // Legt die Runde fest, in der die Karte beschworen wurde
  if (player.getId() == 1) 
    game.getBoard().attackerField().addCard(index, creaturePtr); // Fügt eine Karte zum entsprechenden Feld hinzu (Angreiferfeld oder Verteidigerfeld)
  else 
  game.getBoard().defenderField().addCard(index, creaturePtr);
  cout << game.getMessages().getMessage("I_" + creature->getID()); // Drucken einer Nachrichten über einen erfolgreichen Rückruf
  return true;
}

// Handles "Battle" -Befehl
bool CommandHandler::handleBattle(const std::string &input, Game &game)
{
  vector<string> parts;
  stringstream ss(input);
  string word;
  while (ss >> word) parts.push_back(word); // Teilt Benutzereingaben in Teile auf

  if (parts.size() != 3)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }

  string fieldSlot = parts[1];
  string battleSlot = parts[2];
  transform(fieldSlot.begin(), fieldSlot.end(), fieldSlot.begin(), ::toupper); // Wird in Großbuchstaben umgewandelt.
  transform(battleSlot.begin(), battleSlot.end(), battleSlot.begin(), ::toupper);

  auto isValidSlot = [](const string &slot) 
  {
    return slot.size() == 2 &&
           (slot[0] == 'F' || slot[0] == 'B') && // Der Slot muss die Länge 2 haben, mit „F“ oder „B“ beginnen und das zweite Zeichen muss 1–7 sein.
           slot[1] >= '1' && slot[1] <= '7';
  };

  if (!isValidSlot(fieldSlot) || !isValidSlot(battleSlot))
  {
    cout << game.getMessages().getMessage("E_INVALID_SLOT");
    return true;
  }

  Player &player = game.getCurrentPlayer();
  int playerId = player.getId();
  if (fieldSlot[0] != 'F')
  {
    cout << game.getMessages().getMessage("E_NOT_IN_FIELD");
    return true;
  }
  int fieldIndex = fieldSlot[1] - '1';
  Zone &fieldZone = (playerId == 1)
                      ? game.getBoard().attackerField()
                      : game.getBoard().defenderField();
  Card *fieldCard = fieldZone.getCard(fieldIndex); // Wir erhalten einen Verweis auf das Field und die Karte, die sich im angeforderten Steckplatz befindet.
  if (fieldCard == nullptr)
  {
    cout << game.getMessages().getMessage("E_FIELD_EMPTY"); // Wenn keine Karte existiert ist → wird E_FIELD_EMPTY gedruckt.
    return true;
  }
  CreatureCard *creature = dynamic_cast<CreatureCard *>(fieldCard);
  int currentRound = game.getCurrentRound();
  if (creature->getSummonedRound() == currentRound && !creature->hasTrait(Trait::Haste)) // Wenn eine Creature in dieser Runde beschworen wird
                                          // und keine Haste hat → kann sie nicht angreifen und daher nicht in den Kampf eintreten
  {
    cout << game.getMessages().getMessage("E_CREATURE_CANNOT_BATTLE");
    return true;
  }
  if (battleSlot[0] != 'B') // Überprüfen, ob BattleSlot in der BattleZone gültig ist
  {
    cout << game.getMessages().getMessage("E_NOT_IN_BATTLE");
    return true;
  }
  int battleIndex = battleSlot[1] - '1';
  Zone &battleZone = (playerId == 1)
                       ? game.getBoard().attackerBattle()
                       : game.getBoard().defenderBattle();

  if (battleZone.getCard(battleIndex) != nullptr) // Wir prüfen, ob der BattleZone besetzt ist
  {
    cout << game.getMessages().getMessage("E_BATTLE_OCCUPIED");
    return true;
  }

  game.getCurrentPlayer().disableRedraw();
  shared_ptr<Card> cardPtr = fieldZone.extractCard(fieldIndex); // Eine Karte wird aus der Fieldzone entfernt und in die Battlezone gelegt.
  CreatureCard *movedCreature = dynamic_cast<CreatureCard *>(cardPtr.get());

  if (movedCreature)
  {
    movedCreature->setLastFieldOwner(playerId); // Wenn es Creatureskarte ist, dann setzen wir lastFieldOwner ebenfalls
  }
  battleZone.addCard(battleIndex, cardPtr);

  // Logik für das Trait "Challenger"
  if (movedCreature && movedCreature->hasTrait(Trait::Challenger)) // Wenn die angreifende Karte hat die "Challenger" Eigenschaft hat und
  {
    Zone &opponentField = (playerId == 1)
                            ? game.getBoard().defenderField()
                            : game.getBoard().attackerField();

    Zone &opponentBattle = (playerId == 1)
                             ? game.getBoard().defenderBattle()
                             : game.getBoard().attackerBattle();
    // Wir nehmen Bezug auf das Field und die Battle des Gegners, je nachdem, wer gerade an der Reihe ist 

    Card *opponentFieldCard = opponentField.getCard(battleIndex);
    Card *opponentBattleCard = opponentBattle.getCard(battleIndex);

    // Wir prüfen, ob:

    // gibt es eine Karte im Feld

   // gibt es nichts an der gleichen Stelle in der Battle Zone

   // eine Karte im Feld eine tatsächliche Creature ist
    if (opponentFieldCard != nullptr && opponentBattleCard == nullptr &&
        opponentFieldCard->getType() == CardType::Creature)
    {
      shared_ptr<Card> moved = opponentField.extractCard(battleIndex); // Wenn alle Bedingungen erfüllt sind
      opponentBattle.addCard(battleIndex, moved); // die Karte des Gegners wird automatisch in die Battlezone verschoben
      cout << game.getMessages().getMessage("I_CHALLENGER"); // und „I_CHALLENGER“ wird gedruckt.
    }
  }
  // Abschließend prüfen wir, ob
  // die Karte, die in dieser Runde auf das Spielfeld geworfen wird, hat die "HASTE" Eigenschaft
  if (creature->getSummonedRound() == game.getCurrentRound() && creature->hasTrait(Trait::Haste))
  {
    cout << game.getMessages().getMessage("I_HASTE");
  }
  return true;
}

// Handles "Hand" -Befehl
bool CommandHandler::handleHand(const std::string &input, Game &game)
{
  string trimmed = input.substr(4);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }

  Player &player = game.getCurrentPlayer(); // Es wird ein Referenz auf den aktuellen Spieler vorgenommen
  const auto &hand = player.getHand(); // Es wird ständig auf diese Kartenliste verwiesen, damit wir sie durchsehen können
  cout << game.getMessages().getMessage("D_BORDER_HAND");
  if (!hand.empty())
  {
    player.printHand(); // Wenn der Spieler Karten hat, wird player.printHand() aufgerufen
  }
  cout << game.getMessages().getMessage("D_BORDER_D");
  return true;
}

// Handles "Redraw" -Befehl
bool CommandHandler::handleRedraw(const std::string &input, Game &game)
{
  string trimmed = input.substr(6);
  if (trimmed.find_first_not_of(" \t\r\n") != string::npos)
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT");
    return true;
  }
  Player &player = game.getCurrentPlayer();
  if (!player.canRedraw()) // Wir prüfen, ob der Spieler Redraw verwenden darf:
  {
    if (player.getHand().size() < 2) cout << game.getMessages().getMessage("E_REDRAW_NOT_ENOUGH_CARDS"); // Wenn weniger als 2 Handkarten vorhanden sind
    else cout << game.getMessages().getMessage("E_REDRAW_DISABLED"); // Ansonsten
    return true;
  }
  player.performRedraw(); // Wenn Spieler Recht hat, Karten vom Deck zu ziehen
  return true; // dann alle Karten aus der Hand ablegen und n - 1 neue vom Stapel ziehen)
}

// Handles "Spell" -Befehl
bool CommandHandler::handleSpell(const std::string &input, Game &game)
{
  vector<string> parts; // Zerlegt die Eingabe in Wörter:
  stringstream ss(input);
  string word;
  while (ss >> word) parts.push_back(word); // "spell ZMBFY B2" → ["spell", "ZMBFY", "B2"]

  if (parts.size() < 2)
  {
    cout << game.getMessages().getMessage("E_MISSING_CARD");
    return true;
  }

  string cardId = parts[1];
  transform(cardId.begin(), cardId.end(), cardId.begin(), ::toupper); // Die Spell-ID wird großgeschrieben "shock" → "SHOCK"
  if (!game.getCardFactory().isValidCardID(cardId)) // Wenn CardFactory diese ID nicht erkennt
  {
    cout << game.getMessages().getMessage("E_INVALID_CARD");
    return true;
  }
  Card *card = game.getCurrentPlayer().findCardInHandById(cardId); // Wenn der Spieler diese Karte nicht auf der Hand hat
  if (!card)
  {
    cout << game.getMessages().getMessage("E_NOT_IN_HAND");
    return true;
  }
  if (card->getType() != CardType::Spell) // Wenn die Karte ein Creatur und kein Spell ist
  {
    cout << game.getMessages().getMessage("E_NOT_SPELL");
    return true;
  }
  SpellCard *spell = dynamic_cast<SpellCard *>(card); // Die Karte wird in eine SpellCard* umgewandelt
  SpellType type = spell->getSpellType(); // und ihr SpellType wird gelesen, der sein kann (G,T,G)

  if ((type == SpellType::General && parts.size() != 2) ||
      (type != SpellType::General && parts.size() != 3))
  {
    cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT_SPELL");
    return true;
  }
  Player &player = game.getCurrentPlayer();
  int manaCost = spell->getManaCost();
  if (manaCost > player.getMana()) // Wenn der Spieler nicht genug Mana hat
  {
    cout << game.getMessages().getMessage("E_NOT_ENOUGH_MANA"); 
    return true;
  }

  // General spells
  if (type == SpellType::General)
  {
    cout << game.getMessages().getMessage("I_" + cardId); // Zunächst wird eine informative Meldung aus der Meldungsdatei ausgedruckt, z. B.: "I_METOR"
    if (cardId == "BTLCY")
    {
      vector<Zone *> ownZones = { // Je nachdem, ob Spieler 1 oder 2 ausgewählt ist:
        &game.getBoard().attackerBattle(), // attackerField/battle für Spieler 1
        &game.getBoard().attackerField()
      };
      if (player.getId() == 2)
      {
        ownZones = {
          &game.getBoard().defenderBattle(), // defenderField/battle für Spieler 2
          &game.getBoard().defenderField()
        };
      }
      for (Zone *zone: ownZones)
      {
        for (int i = 0; i < 7; ++i) // Jeder Slot (0–6) auf dem Feld und in der Kampfzone wird eingegeben
        {
          Card *c = zone->getCard(i);
          if (c && c->getType() == CardType::Creature) // Wenn eine Karte existiert ist und es sich um eine CreatureCard handelt:
          {
            CreatureCard *creature = dynamic_cast<CreatureCard *>(c);
            if (creature)
            {
              creature->addTrait(Trait::Haste); //Trait::Haste wird hinzugefügt → kann sofort in den Kampf eintreten
              creature->addTrait(Trait::Temporary); // Trait::Temporary wird hinzugefügt → wird später gelöscht (Effekt hält 1 Runde an)
              creature->increaseAttack(3); // Angriff (ATK) erhöht sich um 3
            }
          }
        }
      }
    }
    else if (cardId == "METOR")
    {
      vector<Zone *> zones = { // Wählt alle Zonen auf dem Brett aus, unabhängig davon, wem sie gehören
        &game.getBoard().attackerBattle(), &game.getBoard().defenderBattle(),
        &game.getBoard().attackerField(), &game.getBoard().defenderField()
      };
      for (Zone *zone: zones)
      {
        for (int i = 0; i < 7; ++i) // Jeder Slot (0–6) auf dem Field und in der BattleZone wird eingegeben
        {
          Card *c = zone->getCard(i);
          if (c && c->getType() == CardType::Creature) // Wenn eine Karte existiert ist und es sich um eine CreatureCard handelt:
          {
            CreatureCard *creature = dynamic_cast<CreatureCard *>(c);
            if (creature)
            {
              creature->takeDamage(3); // Erhält 3 Schaden
              if (creature->getHealth() <= 0) // Wenn die Gesundheit der Creature unter 0 liegt, d.h. wenn er stirbt
              {
                shared_ptr<Card> dead = zone->extractCard(i); // aus der Zone entfernt
                int ownerId = (zone == &game.getBoard().attackerBattle() || zone == &game.getBoard().attackerField())
                                ? 1
                                : 2;
                game.getPlayerById(ownerId).addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(dead)); // und wird dem Graveyard des Spielers hinzugefügt
              }
            }
          }
        }
      }
    }
    else if (cardId == "FIRBL")
    {
      Player &enemy = game.getOpponentPlayer(); // Wir erhalten den Gegner und
      int opponentId = enemy.getId(); // seine ID
      vector<Zone *> zones = { // Es werden nur gegnerische Zonen (Field + Battle) ausgewählt
        (opponentId == 1) ? &game.getBoard().attackerBattle() : &game.getBoard().defenderBattle(),
        (opponentId == 1) ? &game.getBoard().attackerField() : &game.getBoard().defenderField()
      };
      for (Zone *zone: zones)
      {
        for (int i = 0; i < 7; ++i)
        {
          Card *c = zone->getCard(i);
          if (c && c->getType() == CardType::Creature)
          {
            CreatureCard *creature = dynamic_cast<CreatureCard *>(c);
            if (creature)
            {
              creature->takeDamage(2); // erhält 2 Schaden
              if (creature->getHealth() <= 0) // Wenn die Gesundheit der Creature unter 0 liegt, d.h. wenn er stirbt
              {
                shared_ptr<Card> dead = zone->extractCard(i); // aus der Zone entfernt
                int ownerId = (zone == &game.getBoard().attackerBattle() || zone == &game.getBoard().attackerField())
                                ? 1
                                : 2;
                game.getPlayerById(ownerId).addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(dead)); // und wird dem Graveyard des Spielers hinzugefügt
              }
            }
          }
        }
      }
    }

    player.removeCardFromHand(card); // Der Spell wird aus der Hand gelöscht
    player.subtractMana(manaCost); // Mana wird verbraucht
    player.disableRedraw(); // redraw() ist für diese Runde deaktiviert
    return true;
  }

  // Target spells
  else if (type == SpellType::Target)
  {
    if (parts.size() != 3)
    {
      cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT_SPELL");
      return true;
    }

    string slot = parts[2];
    transform(slot.begin(), slot.end(), slot.begin(), ::toupper); // // Der Slot wird in Großbuchstaben umgewandelt (zB „f3“ → „F3“)
    if (!regex_match(slot, regex("O?(F|B)[1-7]"))) // "F1" bis "F7" → Unsere Fieldzone, „OF1“ bis „OF7“ → Fieldzone des Gegners
    {
      cout << game.getMessages().getMessage("E_INVALID_SLOT_SPELL");
      return true;
    }
    Zone *zone = nullptr; // (4) Darauf basierend wird der *zone Zeiger gesetzt
    if (slot[0] == 'O') // (1) Wir stellen fest, ob der Slot dem Gegner (O)
    {
      int opponentId = game.getOpponentPlayer().getId();
      zone = (slot[1] == 'F') // (3) und ob es sich um eine Field (F) oder Battlezone (B) handelt.
               ? ((opponentId == 1) ? &game.getBoard().attackerField() : &game.getBoard().defenderField())
               : ((opponentId == 1) ? &game.getBoard().attackerBattle() : &game.getBoard().defenderBattle());
    }
    else // (2) oder uns gehört
    {
      int currentId = game.getCurrentPlayer().getId();
      zone = (slot[0] == 'F')
               ? ((currentId == 1) ? &game.getBoard().attackerField() : &game.getBoard().defenderField())
               : ((currentId == 1) ? &game.getBoard().attackerBattle() : &game.getBoard().defenderBattle());
    }
    int index = slot.back() - '1'; // Der Slot wird in einen Index (0–6) umgewandelt und die Karte abgerufen
    Card *target = zone->getCard(index);
    if (!target || target->getType() != CardType::Creature) // Wenn keine Karte existiert ist oder es sich nicht um eine Creature handelt
    {
      cout << game.getMessages().getMessage("E_TARGET_EMPTY");
      return true;
    }
    CreatureCard *creature = dynamic_cast<CreatureCard *>(target);

    int manaCost = spell->getManaCost(); // Bei einigem Spells (CURSE, CLONE) sind die Manakosten „dynamisch“ – sie hängen von der Karte ab, auf die sie gewirkt werden
    if (manaCost == -1)
    {
      if (cardId == "CURSE") manaCost = creature->getManaCost() + 1;
      else if (cardId == "CLONE") manaCost = (creature->getManaCost() + 1) / 2;
    }
    if (manaCost > game.getCurrentPlayer().getMana()) // Hat der Spieler genug Mana?
    {
      cout << game.getMessages().getMessage("E_NOT_ENOUGH_MANA");
      return true;
    }

    if (cardId == "SHOCK")
    {
      creature->takeDamage(1); // Verursacht 1 Schaden
      if (creature->getHealth() <= 0) // Wenn die Gesundheit der Creature unter 0 liegt, d.h. wenn er stirbt
      {
        std::shared_ptr<Card> removed = zone->extractCard(index); // aus der Zone entfernt
        if (slot[0] == 'O') game.getOpponentPlayer().addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(removed));
        else game.getCurrentPlayer().addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(removed)); // und wird dem Graveyard des Spielers hinzugefügt
      }
    }
    else if (cardId == "MOBLZ")
    {
      creature->addTrait(Trait::Haste); // "Haste" fügt hinzu und 
      creature->increaseAttack(1); // Angriff (ATK) erhöht sich um 1
    }
    else if (cardId == "RRUSH")
    {
      creature->addTrait(Trait::FirstStrike); // "First Strike" und "Temporary" fügt hinzu
      creature->addTrait(Trait::Temporary);
      creature->increaseAttack(2); // Angriff (ATK) erhöht sich um 2
    }
    else if (cardId == "SHILD")
    {
      creature->increaseHealth(2); // Gesundheit (HP) erhöht sich um 2
    }
    else if (cardId == "AMPUT")
    {
      creature->removeFirstTraitAlphabetically(); // Entfernt das erste Trait in alphabetischer Reihenfolge
    }
    else if (cardId == "FINAL")
    {
      creature->addTrait(Trait::Brutal);
      creature->addTrait(Trait::Haste);
      creature->addTrait(Trait::Temporary);
      creature->increaseAttack(3);
    }
    else if (cardId == "LYLTY")
    {
      creature->addTrait(Trait::Haste);
      creature->increaseHealth(1);
    }
    else if (cardId == "ZMBFY")
    {
      creature->addTrait(Trait::Venomous);
      creature->addTrait(Trait::Undying);
    }
    else if (cardId == "BLOOD")
    {
      creature->addTrait(Trait::Brutal);
      creature->addTrait(Trait::Lifesteal);
      int newHP = (creature->getHealth() + 1) / 2; // und dann die HP halbieren:
      creature->decreaseHealth(creature->getHealth() - newHP);
    }
    else if (cardId == "CURSE")
    {
      creature->addTrait(Trait::Temporary);
    }
    else if (cardId == "CLONE")
    {
      Zone &fieldZone = (player.getId() == 1) // Wähl Ihre Fieldzone je nachdem, ob Sie Spieler 1 oder Spieler 2 sind
                          ? game.getBoard().attackerField()
                          : game.getBoard().defenderField();
      int emptyIndex = -1; 
      for (int i = 0; i < 7; ++i)
      {
        if (fieldZone.getCard(i) == nullptr) // Suche nach dem ersten leeren Slot (in den der Klon passt)
        {
          emptyIndex = i; // Wenn der erste leere Slot gefunden wird, speichern Sie seinen Index in emptyIndex
          break;
        }
      }
      if (emptyIndex != -1) // Betritt den Block nur, wenn ein freier Platz vorhanden ist
      {
        shared_ptr<Card> clonedCard = game.getCardFactory().createCardByID(creature->getID()); // Erstellt eine neue Karte mit derselben ID wie das Original
        CreatureCard *clone = dynamic_cast<CreatureCard *>(clonedCard.get()); // Es verwandelt es in eine CreatureCard, sodass wir mit seinen Attributen arbeiten können
        clone->resetStats(); // Setzt ATK/HP auf die Anfangswerte zurück
        clone->setSummonedRound(game.getCurrentRound()); // Protokolliert, dass der Klon in dieser Runde beschworen wurde (wichtig für den Kampf)
        clone->increaseAttack(creature->getAttack() - clone->getAttack()); // Verbessert die Statistiken,
        clone->increaseHealth(creature->getHealth() - clone->getHealth()); // wenn das Original verbessert wurde, kopiert der Klon es
        for (Trait t: creature->getBaseTraits()) // Fügt alle ursprünglichen Traits hinzu, wenn der Klon sie nicht hat
        {
          if (!clone->hasTrait(t)) clone->addTrait(t);
        }
        clone->addTrait(Trait::Haste); // Fügt "Haste" und 
        clone->addTrait(Trait::Temporary); // "Temporary" hinzu
        fieldZone.addCard(emptyIndex, clonedCard); // Platziert den Klon in einem gefundenen leeren Slot
      }
    }
    player.removeCardFromHand(card);
    player.subtractMana(manaCost);
    player.disableRedraw();
    cout << game.getMessages().getMessage("I_" + cardId);
    return true;
  }

  // Graveyard spells
  else if (type == SpellType::Graveyard)
  {
    if (parts.size() != 3)
    {
      cout << game.getMessages().getMessage("E_INVALID_PARAM_COUNT_SPELL");
      return true;
    }
    string graveId = parts[2]; // Lädt die Ziel-ID aus dem Graveyard
    transform(graveId.begin(), graveId.end(), graveId.begin(), ::toupper); // und konvertiert sie zur Standardisierung in Großbuchstaben
    
    const auto &grave = player.getGraveyard(); // Durchsucht den Graveyard von hinten (die neuesten Karten zuerst) und sucht nach einer Karte mit dieser ID
    auto it = std::find_if(grave.rbegin(), grave.rend(),
                           [&](const std::shared_ptr<CreatureCard> &c) { return c->getID() == graveId; });
    if (it == grave.rend()) // Wenn keine solche Karte gefunden wird
    {
      cout << game.getMessages().getMessage("E_NOT_IN_GRAVEYARD");
      return true;
    }
    std::shared_ptr<CreatureCard> graveCreature = *it;

    if (cardId == "MEMRY")
    {
      int manaCost = (graveCreature->getManaCost() + 1) / 2; // Mana kostet die Hälfte der ursprünglichen Kosten
      if (manaCost > player.getMana())
      {
        cout << game.getMessages().getMessage("E_NOT_ENOUGH_MANA");
        return true;
      }
      Zone &playerField = (player.getId() == 1) // Feldzone bestimmen
                            ? game.getBoard().attackerField()
                            : game.getBoard().defenderField();
      int emptyIndex = -1;
      for (int i = 0; i < 7; ++i) // Jeder Slot (0–6) auf dem Fieldzone und in der BattleZone wird eingegeben
      {
        if (!playerField.getCard(i)) // getCard(i) gibt einen Zeiger auf die Karte zurück
        {
          emptyIndex = i; // Wenn der erste leere Slot gefunden wird, speichern Sie seinen Index in emptyIndex
          break;
        }
      }
      if (emptyIndex != -1) // Wenn Platz vorhanden ist, erstellen Sie eine neue Karte und platzieren Sie sie
      {
        shared_ptr<Card> revived = game.getCardFactory().createCardByID(graveCreature->getID());
        CreatureCard *revivedCreature = dynamic_cast<CreatureCard *>(revived.get()); // // Erstellt ein neue Karte mit der gleichen ID
        revivedCreature->resetStats(); // Setzt Angriff und Gesundheit zurück (Basiswerte)
        revivedCreature->addTrait(Trait::Haste); // Sie erhält zusätzliche Traits (Haste und Temporary)
        revivedCreature->addTrait(Trait::Temporary);
        playerField.addCard(emptyIndex, revived);
      }
      player.removeCardFromHand(card);
      player.subtractMana(manaCost);
      player.disableRedraw();
      cout << game.getMessages().getMessage("I_MEMRY"); // Eine Infomeldung wird gedruckt
    }
    else if (cardId == "REVIV")
    {
      int manaCost = 2; // REVIV kostet immer 2 Mana
      if (manaCost > player.getMana())
      {
        cout << game.getMessages().getMessage("E_NOT_ENOUGH_MANA");
        return true;
      }

      auto &graveyard = player.getMutableGraveyard(); // gibt die Referenz auf einen veränderlichen Graveyardssvektor zurück
      auto it2 = std::find(graveyard.rbegin(), graveyard.rend(), graveCreature); // finde diese Karte und entferne sie aus dem Graveyard
      if (it2 != graveyard.rend())
      {
        graveyard.erase(std::next(it2).base()); // Wieso std::next(it2).base()?
        // Weil rbegin() einen umgekehrten Iterator zurückgibt und base() für erase() in einen normalen Iterator konvertiert.
      }

      shared_ptr<Card> revived = game.getCardFactory().createCardByID(graveCreature->getID());
      CreatureCard *revivedCreature = dynamic_cast<CreatureCard *>(revived.get()); // Erstellt ein neue Karte mit der gleichen ID
      revivedCreature->resetStats(); // Setzt Angriff und Gesundheit zurück (Basiswerte)
      player.addCardToHand(revived); // Fügt es der Hand des Spielers wieder hinzu, als wäre es gerade gezogen worden

      player.removeCardFromHand(card);
      player.subtractMana(manaCost);
      player.disableRedraw();
      cout << game.getMessages().getMessage("I_REVIV"); // Eine Infomeldung wird gedruckt
    }
    return true;
  }
  return true;
}

// Gibt eine Fehlermeldung für einen unbekannten Befehl aus
bool CommandHandler::printUnknownCommand(const std::string & /*input*/, Game &game)
{
  std::cout << game.getMessages().getMessage("E_UNKNOWN_COMMAND");
  return true;
}