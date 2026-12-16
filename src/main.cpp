#include <cstdint>
#include <cstdio>
#include <openssl/evp.h>
#include <iostream>
#include <string>
#include <windows.h>
#include <vector>
#include <conio.h>

#define ESC "\x1b["
#define RESET ESC "0m"

#define BOLD          ESC "1m"
#define DIM           ESC "2m"
#define ITALIC        ESC "3m"
#define UNDERLINE     ESC "4m"
#define BLINK         ESC "5m"
#define REVERSE       ESC "7m"
#define HIDDEN        ESC "8m"
#define STRIKETHROUGH ESC "9m"

#define NO_BOLD       ESC "22m"
#define NO_ITALIC     ESC "23m"
#define NO_UNDERLINE  ESC "24m"
#define NO_REVERSE    ESC "27m"

#define BLACK   ESC "30m"
#define RED     ESC "31m"
#define GREEN   ESC "32m"
#define YELLOW  ESC "33m"
#define BLUE    ESC "34m"
#define MAGENTA ESC "35m"
#define CYAN    ESC "36m"
#define WHITE   ESC "37m"

#define GRAY          ESC "90m"
#define LIGHT_RED     ESC "91m"
#define LIGHT_GREEN   ESC "92m"
#define LIGHT_YELLOW  ESC "93m"
#define LIGHT_BLUE    ESC "94m"
#define LIGHT_MAGENTA ESC "95m"
#define LIGHT_CYAN    ESC "96m"
#define LIGHT_WHITE   ESC "97m"

#define BG_BLACK   ESC "40m"
#define BG_RED     ESC "41m"
#define BG_GREEN   ESC "42m"
#define BG_YELLOW  ESC "43m"
#define BG_BLUE    ESC "44m"
#define BG_MAGENTA ESC "45m"
#define BG_CYAN    ESC "46m"
#define BG_WHITE   ESC "47m"

#define BG_GRAY          ESC "100m"
#define BG_LIGHT_RED     ESC "101m"
#define BG_LIGHT_GREEN   ESC "102m"
#define BG_LIGHT_YELLOW  ESC "103m"
#define BG_LIGHT_BLUE    ESC "104m"
#define BG_LIGHT_MAGENTA ESC "105m"
#define BG_LIGHT_CYAN    ESC "106m"
#define BG_LIGHT_WHITE   ESC "107m"

#define CUSTOM_RGB(r, g, b)    ESC "38;2;" #r ";" #g ";" #b "m"
#define CUSTOM_BG_RGB(r, g, b) ESC "48;2;" #r ";" #g ";" #b "m"

#define CURSOR_HIDE      ESC "?25l"
#define CURSOR_SHOW      ESC "?25h"
#define CURSOR_HOME      ESC "H"
#define CURSOR_SAVE      ESC "s"
#define CURSOR_RESTORE   ESC "u"

#define CURSOR_UP(n)     ESC #n "A"
#define CURSOR_DOWN(n)   ESC #n "B"
#define CURSOR_RIGHT(n)  ESC #n "C"
#define CURSOR_LEFT(n)   ESC #n "D"

#define CURSOR_GOTO(r, c) ESC #r ";" #c "H"

#define CLEAR_SCREEN      ESC "2J" CURSOR_HOME
#define CLEAR_LINE        ESC "2K"
#define CLEAR_LINE_END    ESC "0K"
#define CLEAR_LINE_START  ESC "1K"

void enableAnsi()
{
    const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE)
        return;

    DWORD mode = 0;
    if(GetConsoleMode(hOut, &mode))
    {
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

std::string makeLink(const std::string& url, const std::string& label)
{
    return "\x1b]8;;" + url + "\x1b\\" + label + "\x1b]8;;\x1b\\";
}

std::vector<uint8_t> deriveBytes(const std::string& magic, const std::string& salt, const std::size_t outLen = 32, const int iterations = 600000)
{
    std::vector<uint8_t> out(outLen);

    const int ok = PKCS5_PBKDF2_HMAC(magic.data(), static_cast<int>(magic.size()),
                               reinterpret_cast<const unsigned char*>(salt.data()), static_cast<int>(salt.size()),
                               iterations, EVP_sha256(), static_cast<int>(out.size()), out.data());

    if(ok != 1)
    {
        throw std::runtime_error("PBKDF2 failed");
    }

    return out;
}

std::string bytesToPassword(const std::vector<uint8_t>& bytes, const std::size_t length = 20)
{
    static const std::string lower = "abcdefghijklmnopqrstuvwxyz";
    static const std::string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static const std::string digits = "0123456789";
    static const std::string symbols = "@#_";
    static const std::string all = lower + upper + digits + symbols;

    if (length < 4 || bytes.size() < length * 2)
    {
        throw std::invalid_argument("Invalid length or insufficient derived bytes");
    }

    std::string pwd;
    pwd.reserve(length);

    pwd.push_back(lower[bytes[0] % lower.size()]);
    pwd.push_back(upper[bytes[1] % upper.size()]);
    pwd.push_back(digits[bytes[2] % digits.size()]);
    pwd.push_back(symbols[bytes[3] % symbols.size()]);

    for (std::size_t i = 4; i < length; ++i)
    {
        pwd.push_back(all[bytes[i] % all.size()]);
    }

    for (std::size_t i = length - 1; i > 0; --i)
    {
        const std::size_t j = bytes[length + i] % (i + 1);
        std::swap(pwd[i], pwd[j]);
    }

    return pwd;
}

void readInputs(std::string& magic, std::string& siteAddress, std::string& username)
{
    printf("Secret code . . . : ");
    printf(CYAN);
    std::getline(std::cin, magic);
    printf(RESET);

    printf("Site address . .  : ");
    printf(CYAN);
    std::getline(std::cin, siteAddress);
    printf(RESET);

    printf("Username of email : ");
    printf(CYAN);
    std::getline(std::cin, username);
    printf(RESET);
}

std::string normalizeAddress(const std::string& address)
{
    size_t beginDomain = 0;
    const size_t protocolPos = address.find("://");
    if(protocolPos != std::string::npos)
        beginDomain = protocolPos + 3;

    size_t endDomain = address.find_first_of("/#?", beginDomain);
    if(endDomain == std::string::npos) endDomain = address.size();

    return address.substr(beginDomain, endDomain - beginDomain);
}

void appendField(std::string& out, const std::string& field)
{
    out += std::to_string(field.size());
    out += "|";
    out += field;
}

std::string buildSalt(const std::string& address, const std::string& username)
{
    std::string salt;
    appendField(salt, "v1");
    appendField(salt, address);
    appendField(salt, username);

    return salt;
}

std::string trim(const std::string& s)
{
    const std::size_t start = s.find_first_not_of(" \t\r\n");
    if(start == std::string::npos)
    {
        return "";
    }
    const std::size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

void waitForEnterOnly()
{
    while(_kbhit())
    {
        _getch();
    }

    while(true)
    {
        int ch = _getch();

        if(ch == 0 || ch == 224)
        {
            _getch();
            continue;
        }

        if(ch == '\r')
        {
            break;
        }
    }
}

int main(int argc, char** argv)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleTitleW(L"Password Generator");

    enableAnsi();

    std::string readmeLink = makeLink("https://github.com/mruncledev/password-generator/blob/main/README.md", "README.md");

    std::string banner;
    banner += YELLOW "PASSWORD GENERATOR V1.0.0\n" RESET;
    banner += "For usage instructions and help, see " LIGHT_BLUE;
    banner += readmeLink.c_str();
    banner += RESET "\n";


    printf(banner.c_str());

    printf("\n");

    std::string magic;
    std::string siteAddress;
    std::string username;

    readInputs(magic, siteAddress, username);

    magic = trim(magic);
    siteAddress = normalizeAddress(trim(siteAddress));
    username = trim(username);

    std::string salt = buildSalt(siteAddress, username);
    const std::vector<std::uint8_t> derived = deriveBytes(magic, salt, 64);
    const std::string password = bytesToPassword(derived, 20);

    printf("\nPASSWORD: " YELLOW);
    printf("%s", password.c_str());
    printf("\n" RESET);

    printf("Press ENTER to exit");

    waitForEnterOnly();

    return 0;
}