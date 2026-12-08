# COM_IndZadanne (IFN_07 / IVer) — Распрацоўка і выкарыстанне COM-кампанентаў у Win32 API

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Навучальны праект на мове **C++** з выкарыстаннем тэхналогіі **Microsoft COM (Component Object Model)** і **Win32 API** (Visual Studio, індывідуальнае заданне), прысвечаны стварэнню ўнутрыпрацэснага COM-сервера (In-Proc DLL) з некалькімі інтэрфейсамі і кліенцкага кансольнага прыкладання.

### Функцыянал праграмы

#### 1. Унутрыпрацэсны COM-сервер (`ServerIndZadanne`)
Рэалізацыя COM-класа `СIFN_07`, які падтрымлівае два карыстальніцкія інтэрфейсы на базе `IUnknown`:
* **Асноўны вылічальны інтэрфейс (`IFN_07`):**
  * `Fun71(int, int, float*)` — выкананне арыфметычнага дзялення двух цэлых лікаў з вяртаннем выніку тыпу `float` (напрыклад, `20 / 7`).
  * `Fun72(int, int, double*)` — вылічэнне выразу з падвойнай дакладнасцю `double` (`a * b / 3.14`).
* **Інтэрфейс метаданых (`IVer`):**
  * `GetAuthor(wchar_t*, wchar_t**)` — фарміраванне і вяртанне радка з інфармацыяй пра распрацоўшчыка (выдзяленне памяці на баку сервера праз `CoTaskMemAlloc`).
* **Механізм `QueryInterface`:** дынамічнае пераключэнне паміж інтэрфейсамі `IFN_07` і `IVer` з карэктным падлікам спасылак (`AddRef` / `Release`).

#### 2. Кліенцкае прыкладанне (`Client`)
Кансольны кліент, які ўзаемадзейнічае з COM-бібліятэкай праз стандартны API:
* **Ініцыялізацыя COM-падсістэмы:** запуск і завяршэнне працы бібліятэкі COM (`CoInitialize`, `CoUninitialize`) з наладай лакалі (`setlocale`) для карэктнага вываду кірыліцы.
* **Актывацыя аб'екта:** стварэнне экзэмпляра кампанента па яго `CLSID` (`CLSID_СIFN_07`) у кантэксце `CLSCTX_INPROC` праз `CoCreateInstance`.
* **Выклік метадаў і кіраванне памяццю:** выкананне вылічэнняў праз `IFN_07`, запыт дадатковага інтэрфейсу `IVer` праз `QueryInterface`, счытванне радка аўтара і вызваленне выдзеленай серверам памяці праз `CoTaskMemFree`.

### Структура рашэння
* **`ServerIndZadanne/`** — праект унутрыпрацэснага COM-сервера (`.dll`), які змяшчае апісанне інтэрфейсаў (`IFN_07.h`), рэалізацыю кампанента, фабрыку класаў (`IClassFactory`) і функцыі рэгістрацыі (`DllRegisterServer` / `DllUnregisterServer`).
* **`Client/`** — кансольнае кліенцкае прыкладанне (`.exe`), якое падключае загаловачны файл `IFN_07.h` і тэстуе працу абодвух інтэрфейсаў.

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **Тэхналогіі:** Microsoft COM (IUnknown, IClassFactory, GUID/CLSID), Win32 API
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio (Windows SDK 10.0)
* **Платформы зборкі:** `x64`, `Win32` (`Debug` / `Release`)

### Зборка, рэгістрацыя і запуск
1. Клануйце рэпазіторый або спампуйце архіў з кодам.
2. Адкрыйце файл рашэння (`.sln`) у **Visual Studio** і збярыце абодва праекты (`Ctrl + Shift + B`) пад адну і тую ж платформу (напрыклад, `x64` або `Win32`).
3. Зарэгіструйце сабраную COM-бібліятэку ў сістэмным рэестры Windows ад імя адміністратара:
   ```cmd
   regsvr32 ServerIndZadanne.dll
   ```
4. Запусціце кліенцкае прыкладанне (`Ctrl + F5` у Visual Studio).
5. *(Апцыянальна)* Для выдалення запісаў пра кампанент з рэестра выканайце:
   ```cmd
   regsvr32 /u ServerIndZadanne.dll
   ```

---

## English

An educational **C++** project built with **Microsoft COM (Component Object Model)** and the **Win32 API** in Visual Studio (Individual Assignment), demonstrating the implementation of an In-Process COM server (`.dll`) exposing multiple interfaces and a console client application.

### Features Overview

#### 1. In-Process COM Server (`ServerIndZadanne`)
Implements the `СIFN_07` COM component supporting two custom `IUnknown`-based interfaces:
* **Primary Math Interface (`IFN_07`):**
  * `Fun71(int, int, float*)` — performs integer division and returns a single-precision floating-point result (`20 / 7`).
  * `Fun72(int, int, double*)` — computes a double-precision expression (`a * b / 3.14`).
* **Metadata Interface (`IVer`):**
  * `GetAuthor(wchar_t*, wchar_t**)` — formats and returns the author's name string using COM task memory allocation (`CoTaskMemAlloc`).
* **Interface Querying (`QueryInterface`):** supports runtime navigation between `IFN_07` and `IVer` with proper reference counting (`AddRef` / `Release`).

#### 2. Console Client Application (`Client`)
A Win32 console client interacting with the COM component:
* **COM Library Lifecycle:** initializes and uninitializes the COM runtime (`CoInitialize`, `CoUninitialize`) with locale setup (`setlocale`) for Unicode/Cyrillic output.
* **Component Activation:** instantiates the component via `CoCreateInstance` using `CLSID_СIFN_07` and `CLSCTX_INPROC`.
* **Method Invocation & Memory Cleanup:** calls calculation methods on `IFN_07`, queries `IVer` via `QueryInterface`, displays the returned author string, and frees server-allocated memory via `CoTaskMemFree`.

### Solution Structure
* **`ServerIndZadanne/`** — In-process COM server DLL project containing interface definitions (`IFN_07.h`), component implementation, class factory (`IClassFactory`), and self-registration exports (`DllRegisterServer` / `DllUnregisterServer`).
* **`Client/`** — Console executable testing `IFN_07` and `IVer` methods via COM API.

### Tech Stack & Requirements
* **Language:** C++
* **Technologies:** Microsoft COM (`IUnknown`, `IClassFactory`, GUID/CLSID), Win32 API
* **IDE:** Microsoft Visual Studio (Windows SDK 10.0)
* **Build Platforms:** `x64`, `Win32` (`Debug` / `Release`)

### Build, Registration & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file in **Visual Studio** and build both projects (`Ctrl + Shift + B`) targeting the same architecture (`x64` or `Win32`).
3. Register the compiled COM DLL in the Windows Registry using an elevated Command Prompt:
   ```cmd
   regsvr32 ServerIndZadanne.dll
   ```
4. Run the client application (`Ctrl + F5` in Visual Studio).
5. *(Optional)* Unregister the COM server when finished:
   ```cmd
   regsvr32 /u ServerIndZadanne.dll
   ```
