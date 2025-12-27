// --------------------------- Game.cpp ---------------------------
//
// Implementiert die Hauptspiellogik, einschließlich Rundenwechsel,
// Kampfphasenauflösung und Verarbeitung der Spielerbefehle.
//
// Gruppe: 051
//
// Autor: Miloš Đukarić, Florian Kerman, Stefan Jović
// ------------------------------------------------------------------------
#include <iostream>
#include <fstream>
#include "CommandHandler.hpp"
#include "Game.hpp"

using namespace std; // zur besseren Lesbarkeit

//---------------------------------------------------------------------------------------------------------------------
///
/// Erstellt das Spielobjekt, lädt Konfigurationsdateien und initialisiert den Spielzustand.
///
/// Dieser Konstruktor lädt alle Karten mit der CardFactory, erstellt die Decks beider Spieler laut
/// Konfiguration, weist die Decks den Spielern zu und teilt die Anfangshand aus. Außerdem wird anhand
/// der Rundenzahl bestimmt, wer Angreifer und wer Verteidiger ist.
///
/// @param gameConfigPath Pfad zur Spielkonfigurationsdatei (Karten, Decks, Runden, Mana usw.)
/// @param messageConfigPath Pfad zur Nachrichtenkonfigurationsdatei für Ausgabetexte
//---------------------------------------------------------------------------------------------------------------------
Game::Game(const string &gameConfigPath, const string &messageConfigPath)
  : cfg(gameConfigPath), // lädt die Spielkonfiguration (z.B. Karten, Decks, HP, Mana)
    msgs(messageConfigPath), // lädt Textmeldungen (z.B. Fehler, Infos)
    factory(), // Erstellt CardFactory
    deck1(), // zwei Deck-Instanzen
    deck2(),
    p1(1, cfg.getPlayerHealth(), cfg.getManaPoolStart()), // zwei Spielerobjekte mit Start-HP und Mana
    p2(2, cfg.getPlayerHealth(), cfg.getManaPoolStart()),
    board(),
    roundNumber(1),
    currentPhase(Phase::Setup),
    boardPrinting(true),
    currentPlayerId(1),
    attacker(nullptr),
    defender(nullptr),
    result(GameResult::None),
    gameConfigPath(gameConfigPath)
{
  // 1) Alle Creatures und Traits-Kartendefinitionen laden
  factory.loadCreatureCards(); // Sie laden alle vorhandenen Karten
  factory.loadSpellCards();

  // 2) Ziehstapel jedes Spielers anhand der Konfiguration initialisieren
  deck1.loadFromIDs(cfg.getPlayer1Deck(), factory); // Fülle das Deck von Spieler 1 mit Karten nach ID
  deck2.loadFromIDs(cfg.getPlayer2Deck(), factory);

  // 3) Decks den Spielern zuweisen und die ersten 6 Karten ziehen
  p1.setDeck(deck1); // Jeder Spieler erhält sein eigenes Deck
  p2.setDeck(deck2);
  p1.drawMultiple(7); // und zieht 7 Karten
  p2.drawMultiple(7);

  updateRolesForNewRound(); // Verwenden die Rundenzahl, um zu entscheiden, wer der Angreifer und wer der Verteidiger ist
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Führt die Hauptspiel-Schleife für Meilestone 1 aus.
///
/// Gibt die Willkommensnachricht und den Anfangszustand des Spielfelds aus.
/// Wenn das Spiel nicht schon durch Konfigurationsbedingungen (z. B. leeres Deck) beendet ist,
/// startet die Eingabeschleife für Spielerbefehle.
/// Nach Ende der Schleife oder Spielabschluss wird das Ergebnis in die Konfigurationsdatei geschrieben.
///
/// @return int Rückgabewert (0 = normale Beendigung)
///---------------------------------------------------------------------------------------------------------------------
int Game::run()
{
  printWelcome(); // Druckt eine Willkommensnachricht (Titel, Rahmen, Nachricht)
  printBoard(); // Zeigt das aktuelle Board an 
  if (!isGameOver()) // Wenn das Spiel nicht sofort vorbei ist (z. B. ein leeres Deck), wird promptPlayer() ausgelöst
  {
    promptPlayer(); // Es ist die Hauptschleife des Spiels, in der der Benutzer Befehle eingibt
  }

  writeResultToConfig(); // Am Ende des Spiels rufen wir diese Funktion auf, um das Ergebnis des Spiels zurück in die Konfigurationsdatei zu schreiben
  return 0;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf den Angreifer zurück.
///
/// @return konstante Referenz auf den aktuellen Angreifer
///---------------------------------------------------------------------------------------------------------------------
const Player &Game::getAttacker() const
{
  return *attacker; // Weil der *attacker auf p1 oder p2 zeigt, können wir mit dieser Methode feststellen, wer in dieser Runde der Angreifer ist
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf den Verteidiger zurück.
///
/// @return konstante Referenz auf den aktuellen Verteidiger
///---------------------------------------------------------------------------------------------------------------------
const Player &Game::getDefender() const
{
  return *defender; // Alles ist gleich wie im oberen Method, nur jetzt für den Verteidiger
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf den Spieler zurück, der gerade am Zug ist.
///
/// @return konstante Referenz auf den aktuellen Spieler
///---------------------------------------------------------------------------------------------------------------------
const Player &Game::getCurrentPlayer() const
{
  return (currentPlayerId == 1) ? p1 : p2; // Anhand dieser ID lässt sich erkennen, wer an der Reihe ist
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt die Willkommensnachricht aus, basierend auf der Nachrichtenkonfiguration.
/// Beinhaltet einen Rahmen und die Rundenschrift.
///---------------------------------------------------------------------------------------------------------------------
void Game::printWelcome()
{
  cout << msgs.getMessage("D_BORDER_D");
  cout << msgs.getMessage("D_WELCOME");
  cout << msgs.getMessage("D_BORDER_D");
  printRoundHeader();
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt das Spielfeld aus, mit Spieler 1 unten positioniert.
///---------------------------------------------------------------------------------------------------------------------
void Game::printBoardWithP1OnBottom()
{
  board.print(roundNumber); // Zeigt das Brett mit Spieler 1 unten (wird in geraden Runden verwendet)
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt das Spielfeld aus, wobei Spieler 2 unten steht.
///---------------------------------------------------------------------------------------------------------------------
void Game::printBoardWithP2OnBottom()
{
  board.print(roundNumber); // Zeigt das Brett mit Spieler 2 oben (wird in ungeraden Runden verwendet)
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Initialisiert die Runde und gibt das Spielfeld je nach aktueller Rundenzahl aus (ungerade/gerade).
///---------------------------------------------------------------------------------------------------------------------
void Game::initRound()
{
  // Entscheiden wir, wer angreift und zeigen das Spielfeld je nach Rundenzahl an 
  if (boardPrinting)
  {
    if (roundNumber == 1 || roundNumber == 4 || roundNumber == 5 ||
        roundNumber == 8 || roundNumber == 9 || roundNumber == 12 ||
        roundNumber == 13 || roundNumber == 16 || roundNumber == 17 ||
        roundNumber == 20 || roundNumber == 21 || roundNumber == 24)
    {
      printBoardWithP2OnBottom(); // Spieler 1 ist Angreifer in Runde 1 (unten)

    }
    else
    {
      printBoardWithP1OnBottom(); // Spieler 2 ist Angreifer (unten) in Runde 2, 3, 6, 7, ...
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Setzt den aktuell aktiven Spieler.
///
/// @param id ID des Spielers, der gesetzt werden soll
///---------------------------------------------------------------------------------------------------------------------
void Game::setCurrentPlayer(int id)
{
  currentPlayerId = id;
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Setzt den aktuell aktiven Spieler.
///
/// @param id ID des Spielers, der gesetzt werden soll
///---------------------------------------------------------------------------------------------------------------------
void Game::printRoundHeader() // Druckt Rounzeile mit runder Zahl, mit ASCII-Rahmen
{
  cout << "\n";
  cout << msgs.getMessage("D_BORDER_D");
  cout << "                                         ROUND " << roundNumber
      << "\n";
  cout << msgs.getMessage("D_BORDER_D");
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Startet die Eingabeschleife für den aktuellen Spieler, wenn das Spiel noch nicht vorbei ist.
///---------------------------------------------------------------------------------------------------------------------
void Game::promptPlayer()
{
  string input;

  // TODO: Hier alles hinzufügen
  // Das Spiel kann auf drei Arten enden:
  // [ ] 1. Ein Spieler hat 0 oder weniger HP. Dieser Spieler verliert, der andere gewinnt.
  //     Wenn beide Spieler gleichzeitig 0 oder weniger HP erreichen, endet das Spiel unentschieden.
  // [x] 2. Ein Spieler muss eine Karte ziehen, hat aber keine Karten mehr im Deck.
  //     Dieser Spieler verliert, der andere gewinnt.
  // [ ] 3. Die maximale Rundenzahl (<MAX_ROUNDS>) wurde überschritten.
  //     Der Spieler mit den meisten HP gewinnt.
  //     Haben beide Spieler gleich viele HP, endet das Spiel unentschieden.

  if (p1.getDeckRemaining() == 0 || p2.getDeckRemaining() == 0) // Zuerst prüfen wir, ob das Deck eines Spielers leer ist:
  {
    cout << endl;
    cout << msgs.getMessage("D_BORDER_GAME_END");
    cout << msgs.getMessage("D_END_DRAW_CARD");
    if (p1.getDeckRemaining() == 0) // Wenn Spieler 1 keine Karten mehr im Deck hat, verliert er dann
    {
      cout << "Player 2 has won! Congratulations!\n";
      result = GameResult::P2_Wins;
    }
    else
    {
      cout << "Player 1 has won! Congratulations!\n";
      result = GameResult::P1_Wins;
    }
    cout << msgs.getMessage("D_BORDER_D");
    return;
  }

  while (!isGameOver()) // Bis das Spiel vorbei ist (!isGameOver())
  {
    cout << "\nP" << getCurrentPlayer().getId() << "> "; // werden vom Spieler Eingaben abgefragt
    if (!getline(cin, input)) // Wir warten auf die Eingabe des Befehls (getline(cin, input)).
    {
      break;
    }

    // Die Schleife nur verlassen, wenn CommandHandler::process false zurückgibt
    if (!CommandHandler::process(input, *this))
    {
      break;
    }
    if (isGameOver()) // Nach jedem Zug wird erneut geprüft, ob das Spiel beendet ist
    {
      break;
    }
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Erhöht die Rundenzahl, prüft Endbedingungen, zieht Karten und aktualisiert Mana.
///---------------------------------------------------------------------------------------------------------------------
void Game::incrementRound()
{
  roundNumber++; // Erhöht die Rundenzahl um 1.

  if (roundNumber > cfg.getMaxRounds()) // Überprüft, ob die Runde die maximal zulässige Anzahl überschritten hat
  {
    cout << "\n" << msgs.getMessage("D_BORDER_GAME_END");
    cout << msgs.getMessage("D_END_MAX_ROUNDS");

    int hp1 = p1.getHealth(); // Wir nehmen die aktuellen HP beider Spieler
    int hp2 = p2.getHealth();

    if (hp1 > hp2) result = GameResult::P1_Wins;
    else if (hp2 > hp1) result = GameResult::P2_Wins;
    else result = GameResult::Tie;

    if (hp1 > hp2)
    {
      cout << "Player 1 has won! Congratulations!\n";
    }
    else if (hp2 > hp1)
    {
      cout << "Player 2 has won! Congratulations!\n";
    }
    else
    {
      cout << msgs.getMessage("D_TIE");
    }

    cout << msgs.getMessage("D_BORDER_D");
    endGame(); // Das Spiel endet
    return;
  }
  if (p1.getDeckRemaining() == 0 || p2.getDeckRemaining() == 0) // Wenn mindestens ein Spieler keine Karten mehr hat, verliert er automatisch
  {
    printRoundHeader();
    cout << "\n" << msgs.getMessage("D_BORDER_GAME_END");
    cout << msgs.getMessage("D_END_DRAW_CARD");

    int currentId = getCurrentPlayer().getId(); // Aktuelle Spieler-ID abrufen (damit wir wissen, wer verloren hat) 

    if (getCurrentPlayer().getDeckRemaining() == 0) // Wenn der aktuelle Spieler keine Karten mehr hat, gewinnt der Gegner und umgekehrt
    {
      cout << "Player " << getOpponentPlayer().getId() << " has won! Congratulations!" << endl;
    }
    else
    {
      cout << "Player " << currentId << " has won! Congratulations!" << endl;
    }

    cout << msgs.getMessage("D_BORDER_D");
    endGame();
    return;
  }

  p1.drawCard(); // Wenn das Spiel fortgesetzt wird, dann beide Spieler ziehen jeweils eine Karte
  p2.drawCard();

  if (roundNumber % 2 == 1) // Jede ungerade Runde erhöht das Mana
  {
    p1.setManaPoolSize(p1.getManaPoolSize() + 1); // Fügt dem Pool +1 hinzu und setzt den aktuellen Manastatus auf das Maximum
    p2.setManaPoolSize(p2.getManaPoolSize() + 1);

    p1.setMana(p1.getManaPoolSize());
    p2.setMana(p2.getManaPoolSize());
  } /*increases Mana in each odd round*/
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Aktualisiert die Rollen von Angreifer und Verteidiger je nach aktueller Rundenzahl.
///---------------------------------------------------------------------------------------------------------------------
void Game::updateRolesForNewRound() // Diese Funktion entscheidet anhand der Rundennummer, wer Angreifer und wer Verteidiger ist
{
  if (roundNumber == 1 || roundNumber == 4 || roundNumber == 5 ||
      roundNumber == 8 || roundNumber == 9 || roundNumber == 12 ||
      roundNumber == 13 || roundNumber == 16 || roundNumber == 17 ||
      roundNumber == 20 || roundNumber == 21 || roundNumber == 24)
  {
    // In den genannten Runden: P1 ist der Angreifer, P2 ist der Verteidiger und P1 ist der erste, der sich bewegt
    setAttacker(p1);
    setDefender(p2);
    setCurrentPlayer(1);
  }
  else // In allen anderen Runden gilt das Gegenteil:
  {
    setAttacker(p2);
    setDefender(p1);
    setCurrentPlayer(2);
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt das Spielfeld für die aktuelle Runde aus, bei geraden Runden wird das Layout gedreht.
///---------------------------------------------------------------------------------------------------------------------
void Game::printBoard()
{
  if (!isBoardPrinting()) // Wenn das Display ausgeschaltet ist, passiert nichts
  {
    return;
  }
  if (roundNumber % 2 == 0) // In geraden Runden ist P1 oben, P2 unten
  {
    board.print(roundNumber); // Spieler 1 oben
  }
  else
  {
    board.print(roundNumber); // Spieler 2 oben
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Behandelt direkten Schaden am Verteidiger, wenn keine Verteidigungskarte vorhanden ist.
///
/// @param damage Höhe des zugefügten Schadens
/// @return true, wenn das Spiel vorbei ist; sonst false
///---------------------------------------------------------------------------------------------------------------------
bool Game::handleDirectHit(int damage)
{
  defender->setHealth(defender->getHealth() - damage); // Reduzieren die Gesundheit des Verteidigers für damage.
  cout << msgs.getMessage("I_DIRECT"); // Druckt die Info -Nachricht, dass es einen DIRECT Treffer gab.

  if (defender->getHealth() <= 0) // Wenn die Gesundheit des Verteidigers jetzt ≤ 0 ist, ist das Spiel vorbei.
  {
    if (attacker->getId() == 1)
    {
      result = GameResult::P1_Wins;
    }
    else
    {
      result = GameResult::P2_Wins;
    } // Weil der Verteidiger verloren hat, ist der Angreifer Gewinner.

    // Endnachrichten: Rahmen, eine Meldung, dass der Spieler besiegt wurde und eine Gratulation an den Gewinner
    cout << "\n" << msgs.getMessage("D_BORDER_GAME_END");
    cout << msgs.getMessage("D_END_PLAYER_DEFEATED");
    cout << "Player " << attacker->getId() << " has won! Congratulations!\n";
    cout << msgs.getMessage("D_BORDER_D");
    endGame();

    return true; 
  }
  return false; // Wenn die Gesundheit des Verteidigers nicht auf 0 oder weniger gesunken ist, gibt die Funktion „false“ zurück:
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Behandelt direkten Schaden am Angreifer, wenn keine angreifende Karte vorhanden ist.
///
/// @param damage Höhe des zugefügten Schadens
/// @return true, wenn das Spiel vorbei ist; sonst false
///---------------------------------------------------------------------------------------------------------------------
bool Game::handleDirectHitToAttacker(int damage)
{
  attacker->setHealth(attacker->getHealth() - damage); // Reduziert die Gesundheit des Angreifers für Schäden.
  cout << msgs.getMessage("I_DIRECT"); // Druckt die Info -Nachricht, dass es einen DIRECT Treffer gab.

  if (attacker->getHealth() <= 0) // Wenn die Gesundheit des Angreifers jetzt ≤ 0 ist, ist das Spiel vorbei.
  {
    if (defender->getId() == 1)
    {
      result = GameResult::P1_Wins;
    }
    else
    {
      result = GameResult::P2_Wins;
    } // Weil der Angreifer verloren hat, ist der Verteidiger Gewinner.

    // Endnachrichten: Rahmen, eine Meldung, dass der Spieler besiegt wurde und eine Gratulation an den Gewinner
    cout << "\n" << msgs.getMessage("D_BORDER_GAME_END");
    cout << msgs.getMessage("D_END_PLAYER_DEFEATED");
    cout << "Player " << defender->getId() << " has won! Congratulations!\n";
    cout << msgs.getMessage("D_BORDER_D");
    endGame();

    return true; // Das Spiel ist vorbei
  }
  return false; //  Wenn die Gesundheit des Angreifers nicht auf 0 oder weniger gesunken ist, gibt die Funktion „false“ zurück:
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Prüft, ob der aktuelle Spieler auch der Verteidiger ist.
///
/// @return true, wenn aktueller Spieler Verteidiger ist; sonst false
///---------------------------------------------------------------------------------------------------------------------
bool Game::currentPlayerIsDefender() const // Diese Methode prüft, ob der Spieler derzeit abgespielt wird, den Verteidiger.
{
  return &getCurrentPlayer() == defender; // getCurrentPlayer () gibt Referenz auf den aktuellen Spieler zurück
                                         // defender ist Zeiger auf den Spieler, der derzeit als defensiv eingestellt ist
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Gibt eine Referenz auf das Spielerobjekt mit der angegebenen ID zurück.
///
/// @param id Spieler-ID (1 oder 2)
/// @return Referenz auf das entsprechende Spielerobjekt
///---------------------------------------------------------------------------------------------------------------------
Player &Game::getPlayerById(int id)
{
  return (id == 1) ? p1 : p2; // Wenn id == 1, gibt P1 zurück (Spieler 1)
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Verarbeitet die gesamte Kampfphase, einschließlich Traits und Schadensberechnung.
///---------------------------------------------------------------------------------------------------------------------
void Game::processBattlePhase()
{
  cout << "\n" << msgs.getMessage("D_BORDER_BATTLE_PHASE");

  Zone &attackerBattle = (attacker->getId() == 1) // Je nachdem, wer der Angreifer und Verteidiger ist, verbindet er die entsprechenden Battlezonen vom Spielbrett
                           ? board.attackerBattle()
                           : board.defenderBattle();
  Zone &defenderBattle = (defender->getId() == 1)
                           ? board.attackerBattle()
                           : board.defenderBattle();

  // Prüft, ob das Spiel beendet werden soll
  bool gameShouldEnd = false; // Diese Variablen werden verwendet, wenn wir am Ende der Kampfphase prüfen möchten, ob jemand verloren hat (HP <= 0)
  int winnerId = 0; // und den Gewinner eintragen möchten.

  // Verarbeitet die Kampfphase und gibt die Slots aus
  for (int i = 0; i < 7; ++i) //  Überprüft jeden Slot einzeln
  {
    if (p1.getHealth() <= 0 && p2.getHealth() <= 0)
    {
      cout << "\n" << msgs.getMessage("D_BORDER_GAME_END");
      cout << msgs.getMessage("D_END_PLAYER_DEFEATED");
      cout << msgs.getMessage("D_TIE");
      cout << msgs.getMessage("D_BORDER_D");
      endGame();
      return;
    }

    if (isGameOver()) // Wenn das Spiel bereits früher beendet wurde
    {
      return;
    }

    cout << "---------------------------------------- SLOT " << (i + 1)
        << " -----------------------------------------" << endl;


    Card *atkCard = attackerBattle.getCard(i); // Für den angegebenen Slot i wird eine Karte aus dem Battlezone abgerufen
    Card *defCard = defenderBattle.getCard(i);

    // direct hits
    if (!atkCard || atkCard->getType() != CardType::Creature) // Wenn sich im Battleslot des Angreifers nichts befindet oder es sich nicht um eine Creature handelt
    {
      Card *attackerFieldCard = (attacker->getId() == 1) // Wir prüfen, ob er eine Karte im Fieldslot hat
                                  ? board.attackerField().getCard(i)
                                  : board.defenderField().getCard(i);

      if (attackerFieldCard) // Wenn ja, wird es übersprungen.
      {
        continue;
      }

      if (defCard && defCard->getType() == CardType::Creature) // Wenn nicht und der Verteidiger eine Creature hat, dann ist es ein direkter Treffer für den Angreifer
      {
        CreatureCard *defenderCreature = dynamic_cast<CreatureCard *>(defCard);
        if (defenderCreature)
        {
          if (handleDirectHitToAttacker(defenderCreature->getAttack()))
          {
            return;
          }
        }
      }

      continue;
    }

    if (!defCard || defCard->getType() != CardType::Creature) // Wenn der Verteidiger keine Karte hat, schlägt der Angreifer den Spieler direkt (handleDirectHit()).
    {
      CreatureCard *attackerCreature = dynamic_cast<CreatureCard *>(atkCard);
      if (attackerCreature && handleDirectHit(attackerCreature->getAttack()))
      {
        return;
      }
      continue;
    }
    
    // Wenn alles okay ist, geht es zur Kampfphase. Beide Karten sind CreatureCards
    CreatureCard *attackerCreature = static_cast<CreatureCard *>(atkCard);
    CreatureCard *defenderCreature = static_cast<CreatureCard *>(defCard);

    cout << msgs.getMessage("I_FIGHT");

    int defBeforeHP = defenderCreature->getHealth(); // Es merkt sich, wie viele HP der Verteidiger hatte, bevor er getroffen wurde

    // Vorbereitung von Angriffen und Eigenschaften (Traits)
    int attackerDamage = attackerCreature->getAttack();
    int defenderDamage = defenderCreature->getAttack();

    // Es wird geprüft, ob eine der Karten die folgenden Traits besitzt:
    bool attackerBrutal = attackerCreature->hasTrait(Trait::Brutal);
    bool defenderBrutal = defenderCreature->hasTrait(Trait::Brutal);
    bool attackerFirstStrike = attackerCreature->hasTrait(Trait::FirstStrike);
    bool defenderFirstStrike = defenderCreature->hasTrait(Trait::FirstStrike);

    // Behandlung von First Strike
    if (attackerFirstStrike ^ defenderFirstStrike) // Dieser Block wird nur eingegeben, wenn einer FirstStrike hat und der andere nicht
    {
      cout << msgs.getMessage("D_ATTACK_1");
      cout << msgs.getMessage("I_FIRST_STRIKE");

      if (attackerFirstStrike)
      {
        defenderCreature->takeDamage(attackerDamage); // Der Angreifer schlägt zuerst zu, der Verteidiger erleidet Schaden

        if (attackerBrutal && defenderCreature->getHealth() <= 0) // Wenn der Verteidiger durch den Angriff gestorben ist und der Angreifer auch Brutal hat
        {
          int overkill = attackerDamage - defBeforeHP; //  wird der overkill berechnet
          if (overkill > 0)
          {
            defender->setHealth(defender->getHealth() - overkill); // und diese Differenz direkt von den HP des Gegners abgezogen
          }
        }

        if (attackerBrutal) // Egal ob er getötet hat oder nicht – Brutal gibt dem Angreifer +1 für den nächsten Treffer
        {
          attackerDamage += 1;
          cout << msgs.getMessage("I_BRUTAL");
        }

        if (defenderCreature->getHealth() <= 0) // Es ist nichts mehr zu tun, der Verteidiger ist bereits tot
        {
          continue;
        }

        // Wenn der Verteidiger noch lebt und der Angreifer hat Poisoned, wird diese Eigenschaft dem Verteidiger hinzugefügt:
        if (defenderCreature->getHealth() > 0 && attackerCreature->hasTrait(Trait::Poisoned))
        {
          defenderCreature->addTrait(Trait::Poisoned);
          cout << msgs.getMessage("I_POISONED") << endl;
        }

        if (defenderCreature->getHealth() > 0 && attackerCreature->hasTrait(Trait::Venomous))
        {
          defenderCreature->addTrait(Trait::Poisoned);
          cout << msgs.getMessage("I_VENOMOUS");
        }

        // Wenn der Angreifer Lifesteal hat, erhält er HP in Höhe des verursachten Schadens zurück
        if (attackerCreature->hasTrait(Trait::Lifesteal))
        {
          attacker->setHealth(attacker->getHealth() + attackerDamage);
          cout << msgs.getMessage("I_LIFESTEAL");
        }

        // Angriff 2 beginnt
        int attBeforeHP = attackerCreature->getHealth(); // Die HP des Angreifers vor dem Aufprall werden aufgezeichnet

        // Der Verteidiger schlägt nun den Angreifer zurück
        if (defenderCreature->getHealth() > 0)
        {
          cout << msgs.getMessage("D_ATTACK_2");

          attackerCreature->takeDamage(defenderDamage); // Nun greift der Verteidiger mit einem normalen Schuss an

          if (defenderBrutal && attackerCreature->getHealth() <= 0) // Wenn der Angreifer durch den Angriff gestorben ist und der Verteidiger auch Brutal hat
          {
            int overkill = defenderDamage - attBeforeHP; // wird der overkill berechnet
            if (overkill > 0)
            {
              attacker->setHealth(attacker->getHealth() - overkill); // und diese Differenz direkt von den HP des Gegners abgezogen
            }
          }

          if (defenderBrutal) // Egal ob er getötet hat oder nicht – Brutal gibt dem Verteidiger +1 für den nächsten Treffer
          {
            defenderDamage += 1;
            cout << msgs.getMessage("I_BRUTAL");
          }

          if (attackerCreature->getHealth() <= 0) // Es ist nichts mehr zu tun, der Angreifer ist bereits tot
          {
            continue;
          }

          // Wenn der Angreifer noch lebt und der Verteidiger hat Poisoned, wird diese Eigenschaft dem Angreifer hinzugefügt
          if (attackerCreature->getHealth() > 0 && defenderCreature->hasTrait(Trait::Poisoned))
          {
            attackerCreature->addTrait(Trait::Poisoned);
            cout << msgs.getMessage("I_POISONED") << endl;
          }

          // Trait Venomous
          if (attackerCreature->getHealth() > 0 && defenderCreature->hasTrait(Trait::Venomous))
          {
            attackerCreature->addTrait(Trait::Poisoned);
            cout << msgs.getMessage("I_VENOMOUS");
          }

          // Wenn der Verteidiger Lifesteal hat, erhält er HP in Höhe des verursachten Schadens zurück
          if (defenderCreature->hasTrait(Trait::Lifesteal))
          {
            defender->setHealth(defender->getHealth() + defenderDamage);
            cout << msgs.getMessage("I_LIFESTEAL");
          }
        }
      }
      else
      {
        attackerCreature->takeDamage(defenderDamage); // Der Verteidiger schlägt zuerst zu, der Angreifer erleidet Schaden

        if (defenderBrutal && attackerCreature->getHealth() <= 0) // Wenn der Angreifer durch den Angriff gestorben ist und der Verteidiger auch Brutal hat
        {
          int overkill = defenderDamage - attackerCreature->getBaseHP(); //  wird der overkill berechnet
          if (overkill > 0)
          {
            attacker->setHealth(attacker->getHealth() - overkill); // und diese Differenz direkt von den HP des Gegners abgezogen
          } 
        }

        if (defenderBrutal) // Egal ob er getötet oder nicht - Brutal gibt dem Verteidiger +1 für den nächsten Treffer
        {
          defenderDamage += 1;
          cout << msgs.getMessage("I_BRUTAL");
        }

        // Wenn der Angreifer noch lebt und der Verteidiger hat Poisoned, wird diese Eigenschaft dem Angreifer hinzugefügt
        if (attackerCreature->getHealth() > 0 && defenderCreature->hasTrait(Trait::Poisoned))
        {
          attackerCreature->addTrait(Trait::Poisoned);
          cout << msgs.getMessage("I_POISONED") << endl;
        }

        if (attackerCreature->getHealth() > 0 && defenderCreature->hasTrait(Trait::Venomous))
        {
          attackerCreature->addTrait(Trait::Poisoned);
          cout << msgs.getMessage("I_VENOMOUS");
        }

        // Wenn der Verteidiger Lifesteal hat, erhält er HP in Höhe des verursachten Schaden zurück
        if (defenderCreature->hasTrait(Trait::Lifesteal))
        {
          defender->setHealth(defender->getHealth() + defenderDamage);
          cout << msgs.getMessage("I_LIFESTEAL") << endl;
        }

        // Angriff 2 beginnt
        // Der Angreifer schlägt nun den Verteidiger zurück
        if (attackerCreature->getHealth() > 0)
        {
          cout << msgs.getMessage("D_ATTACK_2");

          defenderCreature->takeDamage(attackerDamage); // Nun greift der Angreifer mit einem normallen Schluss an

          if (attackerBrutal && defenderCreature->getHealth() <= 0) // Wenn der Verteidiger durch den Angriff gestorben ist und der Angreifer auch Brutal hat
          {
            int overkill = attackerDamage - defenderCreature->getBaseHP(); // wird der overkill berechnet
            if (overkill > 0)
            {
              defender->setHealth(defender->getHealth() - overkill); // und diese Differenz direkt von den HP des Gegners abgezogen
            }
          }

          if (attackerBrutal) // Egal ob er getötet hat oder nicht - Brutal gibt dem Verteidiger +1 für den nächsten Treffer
          {
            attackerDamage += 1;
            cout << msgs.getMessage("I_BRUTAL");
          }

          // Wenn der Verteidiger noch lebt und der Angreifer hat Poisoned, wird diese Eigenschaft dem Verteidiger hinzugefügt
          if (defenderCreature->getHealth() > 0 && attackerCreature->hasTrait(Trait::Poisoned))
          {
            defenderCreature->addTrait(Trait::Poisoned);
            cout << msgs.getMessage("I_POISONED") << endl;
          }

          if (defenderCreature->getHealth() > 0 && attackerCreature->hasTrait(Trait::Venomous))
          {
            defenderCreature->addTrait(Trait::Poisoned);
            cout << msgs.getMessage("I_VENOMOUS");
          }

          // Wenn der Angreifer Lifesteal hat, erhält er HP in Höhe des verursachten Schaden zurück
          if (attackerCreature->hasTrait(Trait::Lifesteal))
          {
            attacker->setHealth(attacker->getHealth() + attackerDamage);
            cout << msgs.getMessage("I_LIFESTEAL");
          }
        }
      }
    }
    // Bei einem normalen Kampf hat niemand First Strike
    else
    {
      // Angriff 1
      cout << msgs.getMessage("D_ATTACK_1");

      defenderCreature->takeDamage(attackerDamage); // Der Angreifer schlägt zuerst zu, der Verteidiger erleidet Schaden

      if (attackerBrutal && defenderCreature->getHealth() <= 0) // Wenn der Verteidiger durch den Angriff gestorben ist und der Angreifer auch Brutal hat
      {
        int overkill = attackerDamage - defenderCreature->getBaseHP(); // wird der overkill berechnet
        if (overkill > 0)
        {
          defender->setHealth(defender->getHealth() - overkill); // und diese Differenz direkt von den HP des Gegners abgezogen
        }
      }

      if (attackerBrutal) // Egal ob er getötet oder nicht - Brutal gibt dem Angreifer +1 für den nächsten Treffer
      {
        attackerDamage += 1;
        cout << msgs.getMessage("I_BRUTAL");
      }

      // Wenn der Verteidiger noch lebt und der Angreifer hat Poisoned, wird diese Eigenschaft dem Verteidiger hinzugefügt
      if (defenderCreature->getHealth() > 0 && attackerCreature->hasTrait(Trait::Poisoned))
      {
        defenderCreature->addTrait(Trait::Poisoned);
        cout << msgs.getMessage("I_POISONED") << endl;
      }

      if (defenderCreature->getHealth() > 0 && attackerCreature->hasTrait(Trait::Venomous))
      {
        defenderCreature->addTrait(Trait::Poisoned);
        cout << msgs.getMessage("I_VENOMOUS");
      }

      // Wenn der Angreifer Lifesteal hat, erhält er HP in Höhe des verursachten Schaden zurück
      if (attackerCreature->hasTrait(Trait::Lifesteal))
      {
        attacker->setHealth(attacker->getHealth() + attackerDamage);
        cout << msgs.getMessage("I_LIFESTEAL");
      }

      // Angriff 2
      cout << msgs.getMessage("D_ATTACK_2");

      attackerCreature->takeDamage(defenderDamage); //  Der Verteidiger schlägt zuerst zu, der Angreifer erleidet Schaden

      if (defenderBrutal && attackerCreature->getHealth() <= 0) // Wenn der Angreifer durch den Angriff gestorben ist und der Verteidiger auch Brutal hat
      {
        int overkill = defenderDamage - attackerCreature->getBaseHP(); // wird der overkill berechnet
        if (overkill > 0)
        {
         attacker->setHealth(attacker->getHealth() - overkill); // und diese Differenz direkt von den HP des Gegners abgezogen
        }
      }

      if (defenderBrutal) // Egal ob er getötet oder nicht - Brutal gibt dem Verteidiger +1 für den nächsten Treffer
      {
        defenderDamage += 1;
        cout << msgs.getMessage("I_BRUTAL");
      }

      // Wenn der Angreifer noch lebt und der Verteidiger hat Poisoned, wird diese Eigenschaft dem Angreifer hinzugefügt
      if (attackerCreature->getHealth() > 0 && defenderCreature->hasTrait(Trait::Poisoned))
      {
        attackerCreature->addTrait(Trait::Poisoned);
        cout << msgs.getMessage("I_POISONED") << endl;
      }

      if (defenderCreature->hasTrait(Trait::Venomous))
      {
        attackerCreature->addTrait(Trait::Poisoned);
        cout << msgs.getMessage("I_VENOMOUS");
      }

      // Wenn der Verteidiger Lifesteal hat, erhält er HP in Höhe des verursachen Schaden zurück
      if (defenderCreature->hasTrait(Trait::Lifesteal))
      {
        defender->setHealth(defender->getHealth() + defenderDamage);
        cout << msgs.getMessage("I_LIFESTEAL");
      }
    }
  }

  // Nach dem Kampf werden die Creaturs in ihre ursprünglichen Feld-Slots zurückgegeben
  auto returnBattleToFieldZone = [&](Zone &battleZone, Zone &fieldZone,
                                     Player *owner)
  {
    for (int i = 0; i < 7; ++i)
    {
      Card *rawCard = battleZone.getCard(i);
      CreatureCard *rawCreature = dynamic_cast<CreatureCard *>(rawCard); // Wenn die Karte keine Creature ist → überspringen
      if (!rawCreature) continue;

      shared_ptr<Card> movingCard = battleZone.extractCard(i); // Entfernt eine Karte aus der Kampfposition und erhält einen shared_ptr
      CreatureCard *creature = dynamic_cast<CreatureCard *>(movingCard.get());


      if (!creature) continue;

      // Behandle tote Creatures 
      if (creature->getHealth() <= 0) // Wenn es eine Creature Karte ist, die schön tot ist
      {
        if (creature->hasTrait(Trait::Regenerate)) // und wenn diese Karte Regenerate als Trait hatte
        {
          creature->setHealth(creature->getBaseHP()); // dann werden wir HP auf Anfangszustand zurücksetzen, Karte ist gespeichert
          cout << msgs.getMessage("I_REGENERATE");
        }
        else if (creature->hasTrait(Trait::Undying)) // oder wenn diese Karte Undying als Trait hatte
        {
          creature->resetStats(); // setzten Status, Gesundheit zurück  
          creature->removeTrait(Trait::Undying); // entfernen den Trait
          creature->markResurrected(); // verhindern erneute Verarbeitung
          cout << msgs.getMessage("I_UNDYING");

          owner->removeFromGraveyard(std::dynamic_pointer_cast<CreatureCard>(movingCard)); // Diese Karte gelöschen wir aus dem Graveyard

          bool placed = false;
          for (int j = 0; j < 7; ++j)
          {
            if (!fieldZone.getCard(j)) // Wenn sie überlebt hat, versucht sie zum Fieldzone zurückzukehren
            {
              fieldZone.addCard(j, movingCard);
              placed = true;
              break;
            }
          }

          if (!placed)
          {
            owner->addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(movingCard));
            // wenn kein Platz ist, wird die Creatur ins Graveyard geschickt
          }

          continue; // Rest der Schleife überspringen
        }
        else
        {
          owner->addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(movingCard)); // Keine Besonderheit → geht direkt zum Graveyard
          continue;
        }
      }

      // Versuch, auf dem Feld zu platzieren
      bool placed = false;
      for (int j = 0; j < 7; ++j)
      {
        if (!fieldZone.getCard(j)) // Wenn sie überlebt hat, versucht sie zum Fieldzone zurückzukehren
        {
          fieldZone.addCard(j, movingCard);
          placed = true;
          break;
        }
      }

      if (!placed)
      {
        owner->addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(movingCard)); // Keine Besonderheit → geht direkt zum Graveyard
      }
    }
  };

  // Diese Lambda-Funktion wird verwendet, um alle Creatures mit Trait::Temporary aus der FieldZone zu entfernen
  auto cleanUpTemporaryCreatures = [&](Zone &fieldZone, Player *player) // erhält eine Referenz auf fieldZone
  {                                                                     // und Zeiger auf Spieler
    for (int i = 0; i < 7; ++i)
    {
      Card *card = fieldZone.getCard(i);
      CreatureCard *creature = dynamic_cast<CreatureCard *>(card); // Zieht eine Karte und prüft, ob es sich um eine Creature handelt
      if (!creature) continue;

      if (creature->hasTrait(Trait::Temporary))
      {
        cout << msgs.getMessage("I_TEMPORARY");
        shared_ptr<Card> removed = fieldZone.extractCard(i); // entfernt diese Karte aus dem Fieldzone mit extractCard(i) und gibt shared_ptr<Card> zürück
        player->addToGraveyard(std::dynamic_pointer_cast<CreatureCard>(removed)); // und dann fügen wir diese Karte auf dem Graveyard hinzu
      }
    }
  };

  // Diese Lambda-Funktion wird verwendet, um alle Creatures aus dem Graveyard mit Trait::Undying zu verarbeiten und versuchen sie auf das FieldZone zurückzubringen
  auto handleUndyingInGraveyard = [&](Player *player) // erhält einen Zeiger auf den Spieler, dessen Friedhof und Field analysiert werden
  {
    Zone &fieldZone =
        (player->getId() == 1) ? board.attackerField() : board.defenderField(); // Wenn der Spieler P1 ist, verwenden wir attackerField, andernfalls defenderField
    std::vector<std::shared_ptr<CreatureCard> > resurrected;
    for (const auto &card: player->getGraveyard()) // Er sieht sich alle Karten auf dem Graveyard an
    {
      if (card->hasTrait(Trait::Undying))
      {
        cout << msgs.getMessage("I_UNDYING");
        card->resetStats(); // setzten Status(HP, Effekte, vergiftet)
        card->removeTrait(Trait::Undying);
        resurrected.push_back(card); // und fügen wir sie im Vektor (resurrected) hinzu
      }
    }

    for (const auto &card: resurrected) // Für jede Karte aus resurrected versuchen wir einen leeren Platz auf dem fieldzone zu finden
    {
      bool placed = false;
      for (int j = 0; j < 7; ++j)
      {
        if (!fieldZone.getCard(j))
        {
          fieldZone.addCard(j, card);
          placed = true;
          break;
        }
      }

      if (placed) // Wenn es gelungen ist, es zu platzieren, wird es aus dem Graveyard gelöscht
      {
        getPlayerById(player->getId()).removeFromGraveyard(card);
      }
    }
  };


  Zone &field1 =
      (attacker->getId() == 1) ? board.attackerField() : board.defenderField();
  Zone &field2 =
      (defender->getId() == 1) ? board.attackerField() : board.defenderField();
  cout << msgs.getMessage("D_BORDER_BATTLE_END");


  returnBattleToFieldZone(attackerBattle, field1, attacker); // zuerst werden die Karten vom Brett zurückgelegt
  returnBattleToFieldZone(defenderBattle, field2, defender);

  cleanUpTemporaryCreatures(field1, attacker); // dann werden sie gereinigt Temporär
  cleanUpTemporaryCreatures(field2, defender);

  handleUndyingInGraveyard(attacker); // und erst dann schauen wir auf den Graveyard und beleben die mit Undying
  handleUndyingInGraveyard(defender);


  // Falls das Spiel vorbei ist, wird der Endteil ausgegeben
  if (gameShouldEnd)
  {
    cout << "\n" << msgs.getMessage("D_BORDER_GAME_END");
    if (winnerId == 0)
    {
      cout << msgs.getMessage("D_TIE");
    }
    else
    {
      cout << "Player " << winnerId << " has won! Congratulations!\n";
    }
    cout << msgs.getMessage("D_BORDER_D");
    endGame();
    return;
  }
}

//---------------------------------------------------------------------------------------------------------------------
///
/// Fügt das Spielergebnis (Sieg/Niederlage/Unentschieden) an die originale Konfigurationsdatei an.
///---------------------------------------------------------------------------------------------------------------------
void Game::writeResultToConfig()
{
  std::ofstream out(gameConfigPath, std::ios::app);
  if (!out.is_open())
  {
    std::cout << "<I_FILE_WRITE_FAILED>\n";
    return;
  }

  out << "\n";
  switch (result)
  {
    case GameResult::P1_Wins: out << "Player 1 has won! Congratulations!";
      break;
    case GameResult::P2_Wins: out << "Player 2 has won! Congratulations!";
      break;
    case GameResult::Tie: out << "It's a tie...";
      break;
    default: break;
  }

  out << "\n";
  out.close();
}
