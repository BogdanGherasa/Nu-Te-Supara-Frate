## Interfața grafică (UI)

Interfața grafică a jocului **„Nu te supăra, frate!”** a fost dezvoltată folosind **C++ și Qt Widgets**.

Interfața comunică cu logica jocului prin intermediul interfeței `IGame`, fără să depindă direct de implementarea concretă a clasei `Game`. De asemenea, implementează interfața `IGameListener` pentru a primi notificări despre evenimentele produse în timpul jocului.

### Funcționalități implementate

- Meniu principal cu posibilitatea selectării numărului de jucători (2, 3 sau 4).
- Tablă de joc interactivă, cu patru zone colorate pentru jucători.
- Reprezentarea vizuală a celor 40 de poziții de pe traseul principal.
- Desenarea dinamică a pionilor în funcție de pozițiile furnizate de logica jocului.
- Funcționalitate de aruncare a zarului și reprezentarea vizuală a acestuia.
- Evidențierea pionilor care pot fi mutați.
- Selectarea pionilor prin intermediul mouse-ului.
- Mutarea pionilor prin apelul metodei `MovePiece()`.
- Afișarea jucătorului căruia îi aparține tura curentă.
- Afișarea mesajelor pentru mutările reușite sau respinse.
- Notificarea capturării pionilor.
- Afișarea câștigătorului la terminarea jocului.

### Integrarea cu logica jocului

Interfața grafică utilizează următoarele interfețe și metode:

| Interfață / Metodă | Rol |
|---|---|
| `IGame::Produce()` | Creează instanța jocului |
| `IGame::Start()` | Inițializează un joc nou |
| `IGame::RollDice()` | Aruncă zarul |
| `IGame::GetPlayers()` | Returnează lista jucătorilor |
| `IGame::GetCurrentPlayer()` | Returnează jucătorul curent |
| `IGame::GetPiece()` | Returnează informații despre un pion |
| `IGame::GetMovablePieces()` | Returnează pionii care pot fi mutați |
| `IGame::MovePiece()` | Execută mutarea unui pion |
| `IGame::AddListener()` | Înregistrează interfața grafică drept listener |

Interfața `IGameListener` este utilizată pentru recepționarea notificărilor privind aruncarea zarului, mutarea pionilor, capturarea acestora, schimbarea turei și terminarea jocului.

### Instrucțiuni de compilare și pornire

#### Cerințe preliminare

- Sistem de operare Windows.
- Visual Studio 2022.
- Componenta Desktop development with C++.
- Qt 6, configurat pentru MSVC 2022, 64-bit.
- Dependențele configurate în proiect.

#### Pașii de compilare

1. Clonați repository-ul proiectului:

   ```bash
   git clone <adresa-repository-ului>
   ```

2. Deschideți fișierul soluției `.sln` în Visual Studio.

3. Selectați configurația `Debug` și platforma `x64`.

4. Verificați dacă versiunea Qt și compilatorul MSVC corespund configurației proiectului.

5. În Solution Explorer, faceți click dreapta pe proiectul `NuTeSuparaFrateUI` și selectați **Set as Startup Project**.

6. Compilați soluția folosind **Build → Build Solution** sau combinația de taste `Ctrl + Shift + B`.

7. Porniți aplicația folosind `F5` sau butonul Start din Visual Studio.

#### Pașii pentru pornirea jocului

1. Porniți aplicația.
2. Selectați numărul dorit de jucători (2, 3 sau 4).
3. Apăsați butonul **START JOC**.
4. Aruncați zarul folosind butonul **ARUNCA ZARUL**.
5. Selectați unul dintre pionii evidențiați care pot fi mutați.
6. Continuați jocul până când este stabilit un câștigător.

### Structura soluției

Soluția este organizată în următoarele proiecte principale:

| Proiect | Responsabilitate |
|---|---|
| `Nu-Te-Supara-Frate` | Implementarea logicii și a regulilor jocului |
| `NuTeSuparaFrateUI` | Implementarea interfeței grafice și interacțiunea cu utilizatorul |
| `Tests` | Testarea automată a logicii jocului |

Proiectul UI este responsabil pentru reprezentarea vizuală și interacțiunea cu jucătorii, în timp ce proiectul Logic gestionează regulile și starea jocului.
