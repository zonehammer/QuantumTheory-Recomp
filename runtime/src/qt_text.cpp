// Quantum Theory: the game's messages without "Xbox 360" and "Xbox LIVE" ("controller", "online").
//
// The messages are UTF-16 strings in the game's program (default.xex), one after the other per
// language: Japanese, Italian, Spanish, German, French and English. A table of pointers names them,
// so a shorter string can simply take the old one's place. Each is replaced once, in memory, as the
// game is loaded (module.cpp); nothing on disc changes. None is longer than the string it replaces.
#include "game.h"

#if GAME_QT
#include "log.h"

#include <cstdint>
#include <cstring>
#include <iterator>
#include <string_view>

namespace qt::text
{
    namespace
    {
        // The USA disc's program has the same messages, all this much lower.
        constexpr uint32_t kMessagesLower = QT_DISC_USA ? 16 : 0;

        struct Line { uint32_t at; std::u16string_view text; };

        const Line kLines[] = {
            // Japanese
            { 0x820CBFE8, u"オンラインの利用が制限されています。\n保護者による設定を確認して下さい。" },
            { 0x820CC114, u"オンラインに、サインインして下さい。" },
            { 0x820CC1A0, u"オンラインとの接続が切断されました。\n元の画面に戻ります。" },
            { 0x820CC348, u"ゲームプレイにはコントローラーをご利用ください。\nコントローラーをご利用でない場合、ゲームの進行に不都合が生じることがあります。" },
            { 0x820CC3F0, u"破損しているダウンロード コンテンツがありました。\n破損したダウンロード コンテンツは使用できません。\n壊れているコンテンツを削除して、\n再度ダウンロードしてください。" },
            { 0x820CC838, u"使用中のコントローラーと接続が切れました。" },
            // Italian
            { 0x820CCD60, u"Al momento il gioco online risulta bloccato. Verifica le impostazioni familiari." },
            { 0x820CCE18, u"Devi poter comunicare online per invitare altri giocatori." },
            { 0x820CCFEC, u"Accedi online." },
            { 0x820CD0B8, u"Disconnesso. Ritorno alla schermata precedente in corso..." },
            { 0x820CD290, u"Si prega di utilizzare un controller standard per giocare a questo gioco. Il mancato utilizzo di un controller standard potrebbe provocare errori durante il gioco." },
            { 0x820CD3F8, u"È stato individuato un contenuto scaricabile danneggiato. Non è possibile utilizzare un contenuto scaricabile danneggiato.\n\nSi prega di eliminare il contenuto danneggiato e di scaricarlo nuovamente." },
            { 0x820CDF00, u"Il controller è stato scollegato." },
            // Spanish
            { 0x820CE780, u"El juego online está bloqueado debido al control parental." },
            { 0x820CE800, u"Tienes que poder comunicarte online para invitar a otros jugadores." },
            { 0x820CE9B8, u"Por favor iniciar sesión online." },
            { 0x820CEA98, u"Desconectado. Volver a la pantalla anterior." },
            { 0x820CEC38, u"Por favor, usa un mando estándar para jugar a este juego. Puede haber errores durante el juego si no usas un mando estándar." },
            { 0x820CED58, u"Se ha encontrado contenido erróneo descargado. No puedes usar contenido erróneo descargado.\n\nPor favor, borra el contenido y descárgalo de nuevo." },
            { 0x820CF740, u"Se ha desconectado el mando." },
            // German
            { 0x820CFF20, u"Das Online-Spiel ist im Moment blockiert. Überprüfen Sie die Einstellungen des Jugendschutzes." },
            { 0x820CFFF8, u"Sie müssen online kommunizieren können, um andere Spieler einladen zu können." },
            { 0x820D0200, u"Bitte online anmelden." },
            { 0x820D02D8, u"Die Verbindung wurde getrennt. Kehre zurück zum vorherigen Bildschirm." },
            { 0x820D0490, u"Bitte benutzen Sie einen Standard-Controller, um dieses Spiel zu spielen. Wenn Sie keinen Standard-Controller benutzen, kann es während des Spielverlaufs zu Fehlern kommen." },
            { 0x820D0610, u"Fehlerhafter Inhalt zum Herunterladen gefunden. Sie können den fehlerhaften Inhalt zum Herunterladen nicht benutzen.\n\nBitte löschen Sie den Inhalt und laden Sie ihn erneut herunter." },
            { 0x820D0FA8, u"Der Controller wurde entfernt." },
            // French
            { 0x820D1790, u"Le jeu en ligne est momentanément bloqué. Veuillez vérifier les paramètres définis par vos parents ou votre tuteur légal." },
            { 0x820D18A0, u"Vous devez être en mesure de communiquer en ligne pour pouvoir inviter d'autres joueurs." },
            { 0x820D1AB8, u"Veuillez vous connecter en ligne." },
            { 0x820D1B98, u"La connexion en ligne a été perdue. Retour à l'écran précédent." },
            { 0x820D1D60, u"Veuillez utiliser une manette standard avec ce jeu. Des erreurs peuvent survenir pendant le jeu si vous n'utilisez pas de manette standard." },
            { 0x820D1EA0, u"Contenu téléchargeable endommagé détecté. Vous ne pouvez pas utiliser de contenu téléchargeable endommagé.\n\nVeuillez effacer ce contenu et le télécharger à nouveau." },
            { 0x820D28E4, u"Manette déconnectée." },
            // English
            { 0x820D3128, u"Online play is currently blocked. Please check your Family Settings." },
            { 0x820D31D0, u"You must be able to communicate online in order to invite other players." },
            { 0x820D3390, u"Please sign in to go online." },
            { 0x820D3468, u"Online connection lost. Returning to previous screen. " },
            { 0x820D38D8, u"ストレージ機器が、本体から抜かれました。" },   // Japanese in the English list too
            { 0x820D3918, u"Please use a standard controller to play this game. Errors may occur during gameplay if you do not use a standard controller." },
            { 0x820D3A40, u"Corrupted downloadable content was found. You cannot use corrupted downloadable content.\n\nPlease delete the content and download it again." },
            { 0x820D41F0, u"The controller has been disconnected." },
        };

        uint16_t Be16(const uint8_t* p) { return uint16_t(p[0] << 8 | p[1]); }

        // The string's length if it is one that says "Xbox"; else 0 (another version of the game).
        size_t XboxString(const uint8_t* p)
        {
            static const char16_t kWord[] = u"Xbox";
            bool found = false;
            for (size_t n = 0; n < 400; n++)
            {
                if (!Be16(p + n * 2))
                    return found ? n : 0;
                size_t i = 0;
                while (i < 4 && Be16(p + (n + i) * 2) == kWord[i])
                    i++;
                found |= i == 4;
            }
            return 0;
        }
    }

    // image: the game's program as loaded, whose first byte is at guest address base.
    void ReplaceMessages(uint8_t* image, uint32_t base, uint32_t size)
    {
        size_t done = 0;
        for (const Line& line : kLines)
        {
            const uint32_t at = line.at - kMessagesLower;
            if (at < base || at - base + 1024 > size)
                continue;
            uint8_t* p = image + (at - base);
            const size_t room = XboxString(p);
            if (line.text.size() > room)
                continue;
            std::memset(p, 0, room * 2);
            for (size_t i = 0; i < line.text.size(); i++)
            {
                p[i * 2] = uint8_t(line.text[i] >> 8);
                p[i * 2 + 1] = uint8_t(line.text[i]);
            }
            done++;
        }
        Log("Text: \"Xbox\" taken out of %zu of %zu messages", done, std::size(kLines));
    }
}
#endif
