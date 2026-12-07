# প্রজেক্ট লাইভ করার গাইড (GitHub + Render)

এই গাইড শেষ করলে তোমার প্রজেক্টের দুটো লিংক থাকবে:
- **GitHub লিংক** (কোড দেখানোর জন্য): `https://github.com/তোমার-নাম/zakat-calculator`
- **লাইভ ওয়েবসাইট** (যেকেউ ব্রাউজারে খুলে ব্যবহার করতে পারবে): `https://zakat-calculator-xxxx.onrender.com`

---

## আগে একটা জিনিস বুঝে নাও: GitHub Pages কেন কাজ করবে না?

GitHub Pages শুধু HTML/CSS/JS ফাইল দেখাতে পারে, **C++ প্রোগ্রাম চালাতে পারে না**। আমাদের প্রজেক্টে যাকাতের হিসাব C++ করে, তাই GitHub Pages-এ রাখলে পেজ খুলবে ঠিকই, কিন্তু **Calculate চাপলে কাজ করবে না**।

তাই কাজটা এভাবে ভাগ করা হয়েছে:
```
GitHub  →  কোড রাখার জায়গা
Render  →  GitHub থেকে কোড নিয়ে C++ compile করে ২৪ ঘণ্টা চালায় (ফ্রি)
```
Render কোড compile করে `Dockerfile` দেখে। এই ফাইল প্রজেক্টে আগে থেকেই দেওয়া আছে, তোমাকে নতুন করে কিছু লিখতে হবে না।

---

## ধাপ ১: GitHub-এ কোড আপলোড (কোনো কমান্ড ছাড়া)

1. https://github.com-এ গিয়ে **Sign up** করে একাউন্ট খোলো (আগে থেকে থাকলে Sign in)।
2. উপরে ডান পাশের **+** চিহ্ন → **New repository**।
3. **Repository name:** `zakat-calculator`
   - **Public** সিলেক্ট করো।
   - বাকি কিছু টিক দেবে না।
   - **Create repository** চাপো।
4. নতুন পেজে **"uploading an existing file"** লিংকে ক্লিক করো।
5. তোমার কম্পিউটারে `ZakatCalculator` ফোল্ডারটা খোলো। ভেতরের নিচের জিনিসগুলো সিলেক্ট করে ব্রাউজারে **টেনে এনে ছেড়ে দাও (drag & drop)**:
   - `src` ফোল্ডার
   - `web` ফোল্ডার
   - `docs` ফোল্ডার
   - `Dockerfile` ← **এটা অবশ্যই লাগবে**
   - `README.md`, `build.bat`, `build.sh`, `.gitignore`, `.dockerignore`

   ⚠️ `ZakatCalculator.exe` আপলোড করবে না। GitHub-এ শুধু সোর্স কোড রাখা নিয়ম।

   > `.gitignore`, `.dockerignore` ফাইলগুলো দেখতে না পেলে: Windows File Explorer-এ **View → Show → Hidden items**-এ টিক দাও। আর এই দুটো না গেলেও সমস্যা নেই।
6. নিচে **Commit changes** চাপো।
7. Repository পেজে গিয়ে দেখে নাও `src`, `web` ফোল্ডার আর `Dockerfile` আছে কিনা।

### (অপশনাল) Git কমান্ড দিয়ে আপলোড
Git ইনস্টল করা থাকলে (https://git-scm.com) `ZakatCalculator` ফোল্ডারে Command Prompt খুলে এগুলো লেখো:
```
git init
git add .
git commit -m "Zakat Calculator - C++ OOP project"
git branch -M main
git remote add origin https://github.com/তোমার-ইউজারনেম/zakat-calculator.git
git push -u origin main
```
(`.gitignore` থাকায় exe ফাইল নিজে থেকেই বাদ পড়বে।)

---

## ধাপ ২: Render-এ লাইভ করা (ফ্রি)

1. https://render.com-এ যাও → **Get Started** → **GitHub দিয়ে Sign up** করো। এতে Render তোমার GitHub দেখতে পারবে।
2. Dashboard-এ **+ New** → **Web Service**।
3. লিস্ট থেকে **zakat-calculator** repository সিলেক্ট করো।
   - লিস্টে না দেখালে **"Configure account"** চেপে GitHub থেকে ওই repository-তে অনুমতি দাও।
4. সেটিংস এভাবে দাও:

   | ঘর | কী দেবে |
   |---|---|
   | Name | `zakat-calculator` |
   | Language / Runtime | **Docker** (নিজে থেকেই সিলেক্ট হয়ে থাকার কথা) |
   | Branch | `main` |
   | Region | **Singapore** (বাংলাদেশের সবচেয়ে কাছে) |
   | Instance Type | **Free** |

   বাকি সব যেমন আছে তেমন রাখো।
5. **Deploy Web Service** (বা Create Web Service) চাপো।
6. ৩–৬ মিনিট অপেক্ষা করো। লগে C++ compile হতে দেখবে। শেষে লেখা আসবে **"Your service is live 🎉"**।
7. পেজের উপরে বাম দিকে লিংক থাকবে, যেমন `https://zakat-calculator-ab12.onrender.com`। এটাই তোমার **লাইভ ওয়েবসাইট**। মোবাইল থেকেও খোলা যাবে।

---

## ধাপ ৩: GitHub-এ লাইভ লিংক যোগ করা (দেখতে ভালো লাগে)

GitHub repository পেজে ডান দিকে **About**-এর পাশের ⚙️ চাপো → **Website** ঘরে Render-এর লিংক বসাও → **Save**।

---

## খুব জরুরি: ফ্রি প্ল্যানের "ঘুম" (sleep)

Render-এর ফ্রি সার্ভার **১৫ মিনিট কেউ ব্যবহার না করলে ঘুমিয়ে পড়ে**। তারপর প্রথমবার খুললে ৩০–৬০ সেকেন্ড লোড হতে সময় নেয়, পরে আবার দ্রুত চলে।

👉 **প্রেজেন্টেশনের ৫ মিনিট আগে লিংকটা একবার খুলে রাখো।** তাহলে স্যারের সামনে সাথে সাথে খুলবে।

👉 ইন্টারনেট না থাকলে কী করবে? ব্যাকআপ হিসেবে ল্যাপটপে `build.bat` / `ZakatCalculator.exe` চালিয়ে লোকালি দেখানোর জন্য রেডি থাকো।

---

## কোড বদলালে লাইভ সাইট কীভাবে আপডেট হবে?

GitHub-এ ফাইল আপডেট করলেই (আবার upload/commit, বা `git push`) Render **নিজে থেকেই** নতুন করে compile করে সাইট আপডেট করে দেয়। এতে ২–৫ মিনিট লাগে।

---

## কোডে লাইভ করার জন্য কী পরিবর্তন করা হয়েছে? (স্যার জিজ্ঞেস করলে)

| কী | কেন |
|---|---|
| `main.cpp`: `PORT` environment variable পড়ে | Render নিজে ঠিক করে দেয় কোন port-এ চলতে হবে |
| `HttpServer(port, allowOutside)` | লোকালি শুধু নিজের কম্পিউটার (127.0.0.1) থেকে খোলা যায়, আর ক্লাউডে সবাই (0.0.0.0) খুলতে পারে |
| ক্লাউডে ব্রাউজার খোলে না | সার্ভারে কোনো স্ক্রিন নেই |
| `Dockerfile` | Render-কে বলে: gcc দিয়ে compile করো, তারপর `web` ফোল্ডারসহ প্রোগ্রাম চালাও |

**বলতে পারো:** "একই C++ কোড আমার ল্যাপটপেও চলে, আবার ইন্টারনেটের সার্ভারেও চলে। কোথায় চলছে সেটা প্রোগ্রাম নিজেই PORT environment variable দেখে বুঝে নেয়।"

---

## সমস্যা হলে

| সমস্যা | সমাধান |
|---|---|
| Render বলছে "No Dockerfile found" | GitHub-এ `Dockerfile` আপলোড হয়নি, অথবা কোনো ফোল্ডারের ভেতরে চলে গেছে। এটাকে repository-র একদম উপরের লেভেলে রাখো (`src`-এর পাশে)। |
| Build log-এ `src/...: No such file` | `src` ফোল্ডার আপলোড হয়নি। আবার আপলোড করো। |
| সাইট খোলে কিন্তু "Could not find web/index.html" | `web` ফোল্ডার আপলোড হয়নি। |
| সাইট খুলতে অনেক সময় নিচ্ছে | ফ্রি সার্ভার ঘুমিয়ে ছিল। ১ মিনিট অপেক্ষা করো। |
| Render কার্ড চাইছে | Free instance type সিলেক্ট করেছ কিনা দেখো। ফ্রি প্ল্যানে সাধারণত কার্ড লাগে না। নিয়ম বদলালে Railway.app বা Koyeb.com-এও একই Dockerfile দিয়ে চালানো যায়। |
