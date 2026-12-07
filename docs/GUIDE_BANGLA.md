# যাকাত ক্যালকুলেটর: সম্পূর্ণ গাইড (C++ OOP + GUI)

এই গাইডে চারটা জিনিস আছে:

1. প্রজেক্টটা কী, আর কীভাবে কাজ করে
2. তোমার কম্পিউটারে কীভাবে চালাবে (ধাপে ধাপে)
3. কোডের কোথায় OOP-র ৪টা স্তম্ভ (pillar) আছে
4. স্যারের সামনে কীভাবে প্রেজেন্ট করবে, আর ভাইভায় কী প্রশ্ন আসতে পারে ও তার উত্তর

---

## ১. প্রজেক্টটা কী?

**Zakat Calculator** একটা প্রোগ্রাম। ব্যবহারকারী তার সোনা, রুপা, নগদ টাকা, ব্যাংক ব্যালেন্স, ব্যবসার মাল, ধার দেওয়া টাকা আর দেনার পরিমাণ দেয়। প্রোগ্রাম হিসাব করে বলে দেয়:

- মোট যাকাতযোগ্য সম্পদ কত
- দেনা বাদ দিলে নিট সম্পদ কত
- নিসাব কত (সোনা বা রুপার হিসাবে)
- যাকাত ফরজ কিনা, আর ফরজ হলে কত টাকা দিতে হবে (২.৫%)

### GUI কীভাবে কাজ করে? (খুব গুরুত্বপূর্ণ, স্যার এটা জিজ্ঞেস করতে পারেন)

```
 ┌───────────────────────┐   ফর্মের ডাটা পাঠায়         ┌──────────────────────────┐
 │  ব্রাউজার (GUI)        │  ───────────────────────▶  │  C++ প্রোগ্রাম             │
 │  HTML + CSS + JS      │   POST /api/calculate       │  (localhost:8080)         │
 │  শুধু স্ক্রিন দেখায়       │  ◀───────────────────────  │  OOP class দিয়ে হিসাব করে │
 └───────────────────────┘   ফলাফল (JSON) ফেরত দেয়      └──────────────────────────┘
```

- C++ প্রোগ্রামটা চালু হলে নিজের ভেতরে একটা **ছোট ওয়েব সার্ভার** চালু করে (`HttpServer` class)।
- তারপর নিজে থেকেই ব্রাউজার খোলে `http://localhost:8080`। এটাই আমাদের GUI, দেখতে ওয়েবসাইটের মতো।
- ব্যবহারকারী **Calculate Zakat** চাপলে ব্রাউজার ফর্মের তথ্য C++ প্রোগ্রামে পাঠায়।
- **সব হিসাব C++ করে।** JavaScript শুধু ফলাফল সুন্দর করে দেখায়।
- ইন্টারনেট লাগে না। সবকিছু তোমার নিজের কম্পিউটারেই চলে (localhost)।
- কোনো বাইরের লাইব্রেরি লাগে না। শুধু standard C++ আর অপারেটিং সিস্টেমের socket।

---

## ২. ফোল্ডারের গঠন

```
ZakatCalculator/
├── src/                      ← C++ সোর্স কোড (আসল প্রজেক্ট)
│   ├── FinancialItem.h       ← সবার মূল abstract class
│   ├── Assets.h / .cpp       ← Asset, Gold, Silver, Cash, BankBalance ... (inheritance)
│   ├── Liability.h           ← দেনা
│   ├── NisabRule.h           ← GoldNisab, SilverNisab (polymorphism)
│   ├── ZakatCalculator.h/.cpp← আসল হিসাবের "মস্তিষ্ক"
│   ├── FormData.h / .cpp     ← ব্রাউজার থেকে আসা ফর্ম পড়ে
│   ├── HttpServer.h / .cpp   ← ছোট ওয়েব সার্ভার (socket দিয়ে বানানো)
│   ├── Json.h                ← ফলাফল JSON আকারে লেখার helper
│   └── main.cpp              ← প্রোগ্রাম এখান থেকে শুরু হয়
├── web/                      ← GUI (ব্রাউজারে যা দেখায়)
│   ├── index.html
│   ├── style.css
│   └── app.js
├── docs/
│   ├── GUIDE_BANGLA.md       ← এই ফাইল
│   ├── CLASS_DIAGRAM.md      ← ক্লাস ডায়াগ্রাম
│   └── screenshot-*.png      ← স্ক্রিনশট (রিপোর্ট/স্লাইডে দিতে পারো)
├── build.bat                 ← Windows-এ ডাবল ক্লিক করলে compile + run
├── build.sh                  ← Linux/Mac-এর জন্য
└── README.md
```

---

## ৩. তোমার কম্পিউটারে চালানোর নিয়ম (Windows)

### ধাপ ১: C++ কম্পাইলার (g++) ইনস্টল করো

কম্পিউটারে আগে থেকে Code::Blocks বা MinGW থাকলে এই ধাপ বাদ দাও। না থাকলে নিচের যেকোনো **একটা** উপায় বেছে নাও:

**উপায় A: MSYS2 (সবচেয়ে ভালো, আমি এটাই সাজেস্ট করব)**
1. https://www.msys2.org থেকে installer নামিয়ে ইনস্টল করো।
2. Start Menu থেকে **"MSYS2 UCRT64"** খোলো, তারপর এই কমান্ড দাও:
   ```
   pacman -S mingw-w64-ucrt-x86_64-gcc
   ```
3. Windows Search-এ "Environment Variables" লিখে খোলো। **Path**-এ এই লাইনটা যোগ করো:
   `C:\msys64\ucrt64\bin`
4. নতুন একটা Command Prompt খুলে `g++ --version` লেখো। ভার্সন দেখালে কাজ হয়ে গেছে।

**উপায় B: Code::Blocks**
- http://www.codeblocks.org/downloads থেকে **"codeblocks-xx.xxmingw-setup.exe"** (যেটার নামে *mingw* আছে) নামাও।
- Code::Blocks দিয়ে চালানোর নিয়ম নিচে আলাদা করে দেওয়া আছে।

### ধাপ ২: Compile আর Run

1. `ZakatCalculator` ফোল্ডারটা যেকোনো জায়গায় রাখো, যেমন `D:\ZakatCalculator`।
2. **`build.bat`-এ ডাবল ক্লিক করো।**
3. কালো একটা উইন্ডো আসবে, "BUILD OK" লেখা দেখাবে, আর ব্রাউজার নিজে থেকেই খুলে যাবে।
4. ব্রাউজার না খুললে নিজে খুলে লেখো: **http://localhost:8080**
5. Windows Firewall অনুমতি চাইলে **Allow** দাও।
6. প্রোগ্রাম বন্ধ করতে কালো উইন্ডোটা বন্ধ করে দাও।

> পরে আবার চালাতে চাইলে compile করার দরকার নেই। সরাসরি `ZakatCalculator.exe`-এ ডাবল ক্লিক করো।
> শুধু খেয়াল রাখবে: exe ফাইল আর `web` ফোল্ডার যেন একই ফোল্ডারে থাকে।

**কমান্ড দিয়ে নিজে compile করতে চাইলে:**
```
cd D:\ZakatCalculator
g++ -std=c++17 -O2 src\main.cpp src\Assets.cpp src\ZakatCalculator.cpp src\FormData.cpp src\HttpServer.cpp -o ZakatCalculator.exe -lws2_32 -static
ZakatCalculator.exe
```

### Code::Blocks দিয়ে চালাতে চাইলে
1. **File → New → Project → Console application → C++**। প্রজেক্টের নাম দাও, আর ফোল্ডার হিসেবে `ZakatCalculator` বেছে নাও।
2. নিজে থেকে তৈরি হওয়া `main.cpp`-টা প্রজেক্ট থেকে Remove করো।
3. **Project → Add files…** দিয়ে `src` ফোল্ডারের সবগুলো `.h` আর `.cpp` ফাইল যোগ করো।
4. **Project → Build options → Compiler settings** থেকে *"Have g++ follow the C++17 ISO standard"*-এ টিক দাও।
5. **Linker settings → Link libraries → Add** চেপে লেখো: `ws2_32`
6. **Project → Properties → Build targets → Execution working dir** হিসেবে `ZakatCalculator` ফোল্ডারটা দাও (যে ফোল্ডারে `web` আছে)।
7. **Build and Run (F9)** চাপো।

### Linux / Mac
```
./build.sh
```

---

## ৪. কীভাবে ব্যবহার করবে (ডেমো দেখানোর সময়)

1. **Fill Sample Data** চাপো। উদাহরণের সব তথ্য নিজে থেকে বসে যাবে।
2. **Calculate Zakat** চাপো।
3. ডান পাশে ফলাফল দেখাবে: **৳ 16,250.00**

উদাহরণের হিসাবটা এরকম (স্যার মিলিয়ে দেখতে চাইলে দেখাতে পারবে):

| বিষয় | টাকা |
|---|---|
| সোনা: 2 ভরি × ১,৮০,০০০ | 3,60,000 |
| রুপা: 5 ভরি × ৩,০০০ | 15,000 |
| নগদ + ব্যাংক + ব্যবসা + বিনিয়োগ + ধার দেওয়া টাকা | 3,25,000 |
| **মোট যাকাতযোগ্য সম্পদ** | **7,00,000** |
| বাদ: দেনা (40,000 + 10,000) | −50,000 |
| **নিট সম্পদ** | **6,50,000** |
| নিসাব (রুপা): 52.5 ভরি × ৩,০০০ | 1,57,500 |
| নিট সম্পদ নিসাবের বেশি, আর ১ বছর পূর্ণ হয়েছে, তাই যাকাত = 6,50,000 × 2.5% | **16,250** |
| বাড়ি/গাড়ি (৩৫ লাখ) | হিসাবে ধরা হয়নি (exempt) |

> **নোট:** Sample-এর দামগুলো শুধু উদাহরণ। আসল ডেমোর আগে BAJUS (বাংলাদেশ জুয়েলার্স সমিতি)-এর ওয়েবসাইট থেকে আজকের সোনা-রুপার দাম দেখে বসিয়ে দিলে আরও ভালো দেখাবে।

আরও কিছু জিনিস যা ডেমোতে দেখাতে পারো:
- **"I have held this wealth for one full lunar year"**-এর টিক তুলে দাও। যাকাত 0 হয়ে যাবে, আর মেসেজে বলবে এক বছর পূর্ণ হয়নি।
- **"I expect the money I lent to be repaid"**-এর টিক তুলে দাও। ধার দেওয়া টাকা "exempt" হয়ে যাবে। এটা polymorphism-এর লাইভ উদাহরণ।
- কোনো ঘরে `-500` লেখো। লাল হয়ে যাবে। (C++ নিজেও negative মান reject করে। এটা encapsulation।)
- Nisab **Gold**-এ বদলাও। নিসাবের পরিমাণ বদলে যাবে।
- **Print / Save as PDF** চাপলে রিসিট প্রিন্ট করা যায়।
- কালো console উইন্ডোতে প্রতিটা হিসাব প্রিন্ট হয়। এটা `operator<<` overloading দিয়ে করা।

---

## ৫. যাকাতের নিয়ম (প্রোগ্রামে যেভাবে ধরা হয়েছে)

| নিয়ম | মান |
|---|---|
| যাকাতের হার | নিট সম্পদের **২.৫%** |
| সোনার নিসাব | ৭.৫ ভরি = **৮৭.৪৮ গ্রাম** |
| রুপার নিসাব | ৫২.৫ ভরি = **৬১২.৩৬ গ্রাম** |
| ১ ভরি | ১১.৬৬৪ গ্রাম |
| হাওল (Hawl) | সম্পদ এক চান্দ্র বছর মালিকানায় থাকতে হবে |
| যাকাতযোগ্য | সোনা, রুপা, নগদ, ব্যাংক, ব্যবসার মাল, শেয়ার/সঞ্চয়, ফেরত পাওয়ার আশা আছে এমন ধার |
| যাকাতমুক্ত | নিজের থাকার বাড়ি, ব্যবহারের গাড়ি, আসবাব |
| বাদ যাবে | এখনই পরিশোধ করতে হবে এমন দেনা, বকেয়া বিল |

> ধর্মীয় মাসআলা নিয়ে আলেমদের মধ্যে কিছু মতভেদ আছে। প্রজেক্টে সবচেয়ে প্রচলিত নিয়মটা ধরা হয়েছে। স্যার জিজ্ঞেস করলে বলবে: "প্রোগ্রামটা হিসাবের একটা টুল। চূড়ান্ত মাসআলার জন্য আলেমের পরামর্শ নেওয়া উচিত।"

---

## ৬. OOP-র ৪টা স্তম্ভ: কোডের কোথায় কী আছে

স্যারকে দেখানোর জন্য প্রতিটার ফাইল আর লাইন নম্বর দেওয়া হলো।

### ১) Abstraction (বিমূর্ততা)
**মানে:** শুধু "কী করবে" সেটা বলা, "কীভাবে করবে" সেটা লুকিয়ে রাখা।

- `src/FinancialItem.h:32`: `virtual double getAmount() const = 0;`
  এটা **pure virtual function**, তাই `FinancialItem` হলো **abstract class**। এর object বানানো যায় না।
- `src/Assets.h:31` (`Asset`) আর `src/Assets.h:45` (`PreciousMetal`) দুটোও abstract।
- `src/NisabRule.h`: `requiredGrams()` pure virtual।
- `HttpServer` class-ও abstraction-এর উদাহরণ। `main.cpp` শুধু `server.get(...)` আর `server.run()` বলে, socket-এর জটিল কাজগুলো ভেতরে লুকানো থাকে।

**বলবে:** "FinancialItem সব আর্থিক জিনিসের একটা সাধারণ ধারণা। প্রত্যেকটার টাকার মান থাকবে, কিন্তু সেটা কীভাবে বের হবে তা প্রতিটা child class নিজে ঠিক করবে।"

### ২) Encapsulation (তথ্য লুকানো)
**মানে:** ডাটা `private` রেখে শুধু function (getter/setter) দিয়ে ব্যবহার করতে দেওয়া, আর ভুল মান ঢুকতে না দেওয়া।

- `src/Assets.h:46`: `PreciousMetal`-এর `weightGrams`, `pricePerGram` দুটোই private।
- `src/Assets.cpp`: `setWeightGrams()`, `setPricePerGram()`, `setAmount()`। এগুলো সবাই `requireNonNegative()` (`src/FinancialItem.h:42`) দিয়ে যাচাই করে। Negative দিলে exception ছোড়ে।
- `src/ZakatCalculator.h:34`: `ZakatResult`-এর সব ডাটা private। শুধু `ZakatCalculator` (friend) লিখতে পারে, বাকিরা শুধু getter দিয়ে পড়তে পারে।

**ডেমো:** GUI-তে cash-এ `-5` পাঠালে C++ উত্তর দেয় *"Cash in hand cannot be negative."*

### ৩) Inheritance (উত্তরাধিকার)
**মানে:** একটা class আরেকটা class-এর বৈশিষ্ট্য পেয়ে যায় ("is-a" সম্পর্ক)।

```
FinancialItem
 ├── Asset
 │    ├── PreciousMetal ── Gold, Silver
 │    └── MonetaryAsset ── Cash, BankBalance, BusinessInventory,
 │                         Investment, Receivable, PersonalProperty
 └── Liability
NisabRule ── GoldNisab, SilverNisab
```
- `src/Assets.h:67`: `class Gold : public PreciousMetal`
- এখানে **multilevel inheritance** আছে: `FinancialItem → Asset → PreciousMetal → Gold`
- আর **hierarchical inheritance** আছে: একটা `MonetaryAsset` থেকে ৬টা class বের হয়েছে।
- `Gold` আর `Silver`-এ ওজন × দাম আবার লিখতে হয়নি, parent class থেকেই পেয়ে গেছে। এটা **code reuse**।

### ৪) Polymorphism (বহুরূপতা)
**মানে:** একই function call, কিন্তু object অনুযায়ী আলাদা কাজ।

- **Runtime polymorphism (virtual function):**
  - `src/ZakatCalculator.h:70`: `std::vector<std::unique_ptr<Asset>> assets;`। Gold, Cash, Receivable সবাই একই লিস্টে আছে **base class pointer** হিসেবে।
  - `src/ZakatCalculator.cpp:43-44`: একটা মাত্র loop-এ `a->isZakatable()` আর `a->getAmount()` কল হয়। কোন object-এর কোন version চলবে, সেটা runtime-এ ঠিক হয়।
  - `src/Assets.h:130`: `Receivable::isZakatable()` টাকা ফেরত পাওয়ার আশা থাকলে true দেয়।
  - `src/Assets.h:142`: `PersonalProperty::isZakatable()` সবসময় false দেয়।
  - `src/main.cpp:92`: ব্যবহারকারীর পছন্দ অনুযায়ী `GoldNisab` বা `SilverNisab` object বানানো হয়। Calculator শুধু `nisabRule->threshold()` কল করে।
- **Compile-time polymorphism (operator overloading):**
  - `src/ZakatCalculator.cpp:117`: `operator<<` overload করা, তাই `std::cout << result;` লেখা যায়।

**বলবে:** "নতুন কোনো সম্পদ, যেমন Crypto, যোগ করতে চাইলে শুধু একটা নতুন class বানাতে হবে। ZakatCalculator-এর কোড একটুও বদলাতে হবে না। এটাই polymorphism-এর সুবিধা।"

### বোনাস OOP ধারণা (জানা থাকলে স্যার খুশি হবেন)
- **Composition (has-a):** `ZakatCalculator` *has* assets, liabilities, nisab rule.
- **Constructor / Destructor, virtual destructor:** `FinancialItem.h`
- **Smart pointer (`unique_ptr`):** memory নিজে থেকেই free হয়, তাই memory leak হয় না।
- **Exception handling:** ভুল ইনপুট দিলে `throw`, আর `HttpServer::dispatch`-এ `try/catch`।
- **friend class / friend function:** `ZakatResult`
- **static member:** `ZAKAT_RATE`, `GRAMS_PER_BHORI`
- **Copy disabled:** `HttpServer(const HttpServer&) = delete;`

---

## ৭. প্রেজেন্টেশন স্ক্রিপ্ট (৫–৭ মিনিট)

প্রেজেন্টেশনের আগে একবার `build.bat` চালিয়ে দেখে নাও সব ঠিক চলছে কিনা।

**১. শুরু (৩০ সেকেন্ড)**
> "আসসালামু আলাইকুম স্যার। আমার প্রজেক্টের নাম **Zakat Calculator**। এটা C++-এ Object-Oriented Programming দিয়ে বানানো, আর এর GUI ব্রাউজারে ওয়েবসাইটের মতো দেখায়। মানুষ অনেক সময় যাকাতের হিসাব করতে গিয়ে ভুল করে। কোন সম্পদ ধরতে হবে, নিসাব কত, দেনা বাদ দিতে হবে কিনা, এসব নিয়ে confusion থাকে। এই প্রোগ্রাম সেই সমস্যা সমাধান করে।"

**২. লাইভ ডেমো (২ মিনিট)**
- `build.bat` চালাও, ব্রাউজার খুলবে।
- Fill Sample Data → Calculate। ৳16,250 দেখাও আর breakdown টেবিল ব্যাখ্যা করো।
- "Money lent repaid"-এর টিক তুলে দিয়ে দেখাও ফলাফল বদলে যায়।
- Hawl-এর টিক তুলে দেখাও।
- কালো console উইন্ডো দেখাও: "এখানে C++ নিজে ফলাফল প্রিন্ট করছে।"

**৩. আর্কিটেকচার (১ মিনিট)**
> "ব্রাউজার শুধু স্ক্রিন। আমার C++ প্রোগ্রাম নিজেই একটা ছোট ওয়েব সার্ভার চালায়, যেটা socket দিয়ে নিজে লিখেছি। ব্রাউজার ফর্মের তথ্য C++-এ পাঠায়, C++ OOP class দিয়ে হিসাব করে JSON ফেরত দেয়।"

**৪. OOP ব্যাখ্যা (২–৩ মিনিট)**
`docs/CLASS_DIAGRAM.md` দেখিয়ে উপরের ৬ নম্বর সেকশন থেকে ৪টা স্তম্ভ একটা একটা করে কোড খুলে দেখাও। সবচেয়ে জোর দেবে `ZakatCalculator.cpp`-এর loop-এ (polymorphism)।

**৫. শেষ (৩০ সেকেন্ড)**
> "ভবিষ্যতে এখানে যাকাতের ইতিহাস ফাইলে সেভ করা, অনলাইন থেকে সোনার দাম আনা, আর বাংলা ভাষার অপশন যোগ করা যায়। ধন্যবাদ স্যার।"

---

## ৮. সম্ভাব্য ভাইভা প্রশ্ন ও উত্তর

**প্রশ্ন: OOP কী?**
উ: প্রোগ্রামকে object আর class দিয়ে সাজানোর পদ্ধতি। এখানে ডাটা আর সেই ডাটার function একসাথে থাকে। এর ৪টা স্তম্ভ: Abstraction, Encapsulation, Inheritance, Polymorphism।

**প্রশ্ন: Abstract class কী? তোমার প্রজেক্টে কোনটা?**
উ: যে class-এ কমপক্ষে একটা pure virtual function (`= 0`) থাকে, তার object বানানো যায় না। আমার প্রজেক্টে `FinancialItem`, `Asset`, `PreciousMetal`, `NisabRule`।

**প্রশ্ন: Virtual function না দিলে কী হতো?**
উ: তখন `Asset*` pointer দিয়ে call করলে সবসময় base class-এর function চলত, Gold বা Cash-এর নিজের version চলত না। ফলে polymorphism কাজ করত না।

**প্রশ্ন: Virtual destructor কেন দিয়েছ?**
উ: base class pointer (`unique_ptr<Asset>`) দিয়ে derived object delete হয়। virtual destructor না থাকলে derived class-এর destructor চলত না, তাই memory ঠিকমতো free হতো না।

**প্রশ্ন: `unique_ptr` কেন?**
উ: এটা smart pointer। scope শেষ হলে নিজে থেকেই memory delete করে, তাই `new`/`delete` হাতে লিখতে হয় না, memory leak-ও হয় না।

**প্রশ্ন: Encapsulation কোথায়?**
উ: সব ডাটা `private`। যেমন `PreciousMetal`-এর `weightGrams`। এগুলো setter দিয়ে সেট হয়, আর setter negative মান reject করে।

**প্রশ্ন: Function overriding আর overloading-এর পার্থক্য?**
উ: Overriding মানে child class parent-এর virtual function নতুন করে লেখে, যেমন `Receivable::isZakatable()`। এটা runtime-এ ঠিক হয়। Overloading মানে একই নামের function বা operator ভিন্নভাবে লেখা, যেমন `operator<<`। এটা compile time-এ ঠিক হয়।

**প্রশ্ন: GUI কীভাবে বানিয়েছ? Qt ব্যবহার করোনি কেন?**
উ: C++ প্রোগ্রাম নিজে একটা HTTP সার্ভার চালায়, আর GUI হলো ব্রাউজারে HTML পেজ। এতে কোনো বড় লাইব্রেরি ইনস্টল করতে হয় না, যেকোনো কম্পিউটারে চলে, আর দেখতে আধুনিক ওয়েবসাইটের মতো হয়। সব হিসাব C++-এই হয়।

**প্রশ্ন: localhost:8080 কী?**
উ: `localhost` মানে নিজের কম্পিউটার (127.0.0.1), আর `8080` হলো port নম্বর, যেখানে আমার প্রোগ্রাম অপেক্ষা করে।

**প্রশ্ন: Socket কী?**
উ: দুটো প্রোগ্রামের মধ্যে নেটওয়ার্কে কথা বলার মাধ্যম। আমার `HttpServer` socket খুলে ব্রাউজারের request শোনে আর উত্তর পাঠায়।

**প্রশ্ন: JSON কী?**
উ: ডাটা আদান-প্রদানের একটা টেক্সট ফরম্যাট, যেমন `{"zakatPayable": 16250.00}`। C++ ফলাফল JSON আকারে পাঠায়, আর JavaScript সেটা পড়ে দেখায়।

**প্রশ্ন: Thread কেন ব্যবহার করেছ?**
উ: ব্রাউজার একসাথে কয়েকটা connection খুলতে পারে। প্রতিটা connection আলাদা thread-এ handle করলে একটার জন্য আরেকটা আটকে থাকে না।

**প্রশ্ন: নিসাব কী? রুপার নিসাব কেন recommended?**
উ: যাকাত ফরজ হওয়ার জন্য ন্যূনতম সম্পদের পরিমাণ। রুপার নিসাব কম টাকায় পূর্ণ হয়, তাই বেশি মানুষের উপর যাকাত আসে আর গরিবরা বেশি উপকৃত হয়। অনেক আলেম এটাই পরামর্শ দেন।

**প্রশ্ন: নতুন ধরনের সম্পদ (যেমন Crypto) যোগ করতে চাইলে কী করবে?**
উ: `MonetaryAsset` থেকে `class Crypto` বানিয়ে `getCategory()` override করব, তারপর `main.cpp`-এ object যোগ করব। `ZakatCalculator` বদলাতে হবে না। এটা **Open/Closed principle**।

**প্রশ্ন: friend class কেন?**
উ: `ZakatResult`-এর ডাটা private। শুধু `ZakatCalculator` যেন সেখানে লিখতে পারে, তাই তাকে friend বানানো হয়েছে। বাকিরা শুধু পড়তে পারে।

---

## ৯. সমস্যা হলে (Troubleshooting)

| সমস্যা | সমাধান |
|---|---|
| `'g++' is not recognized` | কম্পাইলার ইনস্টল হয়নি বা Path-এ যোগ হয়নি। ধাপ ১ আবার দেখো, তারপর **নতুন** Command Prompt খোলো। |
| `undefined reference to WSAStartup` / `__imp_socket` | compile কমান্ডের শেষে `-lws2_32` দাও (Code::Blocks হলে Linker settings-এ `ws2_32`)। |
| `'thread' is not a member of 'std'` | পুরনো MinGW। MSYS2 ইনস্টল করো, অথবা compile কমান্ডে `-DZAKAT_NO_THREADS` যোগ করো। |
| `could not open port 8080` | প্রোগ্রাম আগে থেকেই চালু আছে। আগের কালো উইন্ডো বন্ধ করো। |
| ব্রাউজারে "Could not find web/index.html" | exe ফাইল আর `web` ফোল্ডার একই জায়গায় রাখো, অথবা ZakatCalculator ফোল্ডার থেকে চালাও। |
| "Cannot reach the C++ program" | কালো উইন্ডো বন্ধ হয়ে গেছে। আবার `ZakatCalculator.exe` চালাও, তারপর পেজ refresh করো। |
| Antivirus exe ব্লক করছে | নিজের compile করা exe অনেক সময় এমন হয়। ফোল্ডারটা exclusion-এ যোগ করো। |

---

## ১০. প্রজেক্ট রিপোর্টে কী লিখবে (যদি লাগে)

1. **Title:** Zakat Calculator using C++ Object-Oriented Programming with Web-based GUI
2. **Objective:** সহজে ও নির্ভুলভাবে যাকাতের হিসাব করা।
3. **Tools:** C++17, g++ (MinGW), HTML, CSS, JavaScript, Socket programming
4. **Features:** সোনা/রুপা (গ্রাম/ভরি), ৬ ধরনের সম্পদ, দেনা বাদ, গোল্ড/সিলভার নিসাব, হাওল যাচাই, ইনপুট যাচাই, বিস্তারিত breakdown, প্রিন্ট/PDF
5. **OOP Concepts:** উপরের ৬ নম্বর সেকশন
6. **Class Diagram:** `docs/CLASS_DIAGRAM.md`
7. **Screenshots:** `docs/screenshot-empty.png`, `docs/screenshot-result.png`
8. **Future Work:** হিসাবের ইতিহাস সেভ, অনলাইনে সোনার দাম আনা, বাংলা ভাষা, একাধিক ব্যবহারকারী
9. **Conclusion:** OOP ব্যবহার করায় কোড সাজানো, সহজে বাড়ানো যায় আর আবার ব্যবহার করা যায়।

শুভকামনা! 🌙
