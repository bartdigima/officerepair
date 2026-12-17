#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shlobj.h>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    const wchar_t* title = L"Digima - Aanmeldcache opschonen";
    int choice = MessageBoxW(nullptr,
        L"Microsoft-aanmeldcache verwijderen?\n\n"
        L"De mappen OneAuth en IdentityCache van de huidige gebruiker worden volledig verwijderd.\n"
        L"Sluit eerst Outlook, Teams en andere Microsoft 365-apps.\n"
        L"Daarna kan opnieuw aanmelden nodig zijn.\n\nDoorgaan?",
        title, MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
    if (choice != IDYES) return 0;

    PWSTR localAppData = nullptr;
    HRESULT hr = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &localAppData);
    if (FAILED(hr) || !localAppData) {
        MessageBoxW(nullptr, L"Kan LocalAppData niet vinden.", title, MB_OK | MB_ICONERROR);
        return 1;
    }
    fs::path root = fs::path(localAppData) / L"Microsoft";
    CoTaskMemFree(localAppData);

    std::wstring result;
    bool failed = false;
    for (const wchar_t* name : {L"OneAuth", L"IdentityCache"}) {
        fs::path target = root / name;
        std::error_code ec;
        bool exists = fs::exists(target, ec);
        if (ec) {
            failed = true;
            result += std::wstring(name) + L": fout bij controleren.\n";
        } else if (!exists) {
            result += std::wstring(name) + L": niet aanwezig.\n";
        } else {
            fs::remove_all(target, ec);
            if (ec) {
                failed = true;
                result += std::wstring(name) + L": niet volledig verwijderd (foutcode " + std::to_wstring(ec.value()) + L").\n";
            } else {
                result += std::wstring(name) + L": verwijderd.\n";
            }
        }
    }
    result += L"\nMeld je indien nodig opnieuw aan bij Microsoft 365.";
    MessageBoxW(nullptr, result.c_str(), title, MB_OK | (failed ? MB_ICONWARNING : MB_ICONINFORMATION));
    return failed ? 1 : 0;
}
