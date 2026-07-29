<div align="center">

# 🎨 Color Sorting Machine

### A Mechatronics Rig That Reads an Object's Color with a TCS3200 and Routes It to the Right Bin

![Arduino](https://img.shields.io/badge/Arduino-C%2B%2B-00979D?logo=arduino&logoColor=white)
![Domain](https://img.shields.io/badge/Domain-Mechatronics-1f6feb)
![Sensor](https://img.shields.io/badge/Sensor-TCS3200-8957e5)
[![License: MIT](https://img.shields.io/badge/License-MIT-00C896.svg)](LICENSE)
[![GitHub](https://img.shields.io/badge/GitHub-eahmeddarwish-181717?logo=github)](https://github.com/eahmeddarwish/color-sorting-machine)
![Status](https://img.shields.io/badge/status-corrected%20%26%20verified-brightgreen)

**Built by [Ahmed Darwish](mailto:eahmeddarwish@gmail.com)**

[🚀 Quick Start](#-quick-start--البدء-السريع) · [🎯 Calibration](#-calibration--المعايرة) · [⚠️ Honest Limitations](#-honest-limitations--محدوديات-صادقة)

</div>

![Color sorting machine](docs/hero.png)

---

## 🌍 Overview | نظرة عامة

**[English]**
A small sorting machine: one servo arm brings an object under a **TCS3200 color
sensor**, the sensor reads the object's red/green/blue response, and a second
servo flicks it toward the matching bin. Colors are matched against a small,
**editable calibration table** — add a row to teach it a new color.

**[العربية]**
آلة فرزٍ صغيرة: ذراع servo تُدخِل الجسم تحت **حسّاس ألوان TCS3200**، فيقرأ الحسّاس
استجابة الأحمر/الأخضر/الأزرق، ثم تدفعه ذراعٌ ثانيةٌ نحو الصندوق المطابق. الألوان
تُطابَق بجدول معايرةٍ صغيرٍ **قابلٍ للتعديل** — أضف صفًّا لتعليمه لونًا جديدًا.

---

## ✨ Key Features | أهم المميزات

| Feature | Description |
|---|---|
| 🎨 **TCS3200 reading** | RGB frequency read via the S2/S3 photodiode filters |
| 📋 **Editable table** | Colors + bin angles live in one readable struct array |
| 🦾 **Two-servo motion** | Smooth arm sweep + a sort flick per object |
| 🔁 **Full cycle** | Pick → read → sort → drop → return, then repeat |

---

## 🎯 Calibration | المعايرة

Every sensor and lighting setup reads slightly different numbers. Open the Serial
monitor at 9600, drop a known color under the sensor, note the `R/G/B` values,
and edit the matching row in the `COLORS[]` table (min/max windows per channel).
Add a new row to support a new color.

---

## 🚀 Quick Start | البدء السريع

Install the built-in **Servo** library, wire the TCS3200 (S0–S3 → D4–D7, OUT →
D8) and two servos (D10, D11), open `color_sorting_machine/`, upload, then
calibrate as above.

---

## 🧠 Technical Decisions | قرارات تقنية

- **A table, not an if-ladder.** Colors moved from a long chain of `if/else` into
  a single `COLORS[]` struct array, so adding or retuning a color is one line.
- **Smooth servo sweeps.** The arm moves one degree at a time instead of jumping,
  which is gentler on the mechanism and the object.
- **Documented power hack.** The sensor's VCC/GND are driven from analog pins for
  breadboard convenience — flagged in the code with the clean-build alternative.

---

## ⚠️ Honest Limitations | محدوديات صادقة

**[English]**
- **Lighting-sensitive.** The thresholds must be recalibrated if ambient light changes.
- **Fixed color set.** Only the colors in the table are recognized; everything else is "unknown".
- **Timing-based motion.** Servos move on `delay()`, so the cycle time is fixed, not sensor-closed.

**[العربية]**
- **حسّاسٌ للإضاءة.** يجب إعادة المعايرة لو تغيّر الضوء المحيط.
- **مجموعة ألوانٍ ثابتة.** يتعرّف فقط على ألوان الجدول، والباقي "غير معروف".
- **حركةٌ بالتوقيت.** الذراعان يتحرّكان بـ `delay()`، فزمن الدورة ثابتٌ لا مغلقٌ بالحسّاس.

---

## 🗺️ Roadmap | خطط التطوير

- [x] **Phase 1** — TCS3200 read + table-driven matching + two-servo sort *(current)*
- [ ] **Phase 2** — Auto white-balance / normalization to reduce lighting drift
- [ ] **Phase 3** — A "learn color" mode that captures a row from a sample
- [ ] **Phase 4** — Conveyor + object-present sensor for continuous feeding

---

## 👤 Author | المطور

<div align="center">

**Ahmed Darwish** — *Electrical & Computer Engineer | Python · Arduino · Raspberry Pi · AI/ML*

[![Email](https://img.shields.io/badge/Email-eahmeddarwish%40gmail.com-EA4335?logo=gmail&logoColor=white)](mailto:eahmeddarwish@gmail.com)
[![GitHub](https://img.shields.io/badge/GitHub-eahmeddarwish-181717?logo=github)](https://github.com/eahmeddarwish)

</div>

---

## 📄 License

MIT License — see [LICENSE](LICENSE).

---

<div align="center">

⭐ **If this project is useful, please give it a star on GitHub!** ⭐

*Made with ❤️ by Ahmed Darwish*

</div>
