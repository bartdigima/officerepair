# Digima Cache Cleaner

Kleine native Windows EXE (C++), zonder .NET-runtime. Verwijdert na expliciete bevestiging voor de huidige gebruiker:

- `%LOCALAPPDATA%\Microsoft\OneAuth`
- `%LOCALAPPDATA%\Microsoft\IdentityCache`

Sluit eerst Outlook, Teams en andere Microsoft 365-apps. Het wissen van de cache kan ertoe leiden dat je opnieuw moet aanmelden. Bij vergrendelde bestanden of onvoldoende rechten meldt de tool dat verwijderen niet volledig is gelukt.

## GitHub build

1. Maak een nieuwe GitHub-repository.
2. Upload `main.cpp` en `.github/workflows/build.yml` in de repository-root.
3. Ga naar **Actions > Build kleine Windows EXE > Run workflow** (of push een commit).
4. Download de artifact **DigimaCacheCleaner** en pak de EXE uit.

De EXE wordt niet digitaal ondertekend; SmartScreen kan een waarschuwing geven. Dit project is ontworpen voor Windows x64 en wordt op een Windows GitHub Actions runner gecompileerd.
