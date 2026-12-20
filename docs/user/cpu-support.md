# CsysOS CPU-Support

Dieses Dokument beschreibt die Mindestanforderungen an die Hardware sowie die unterstützten Prozessor-Architekturen und Virtualisierungsumgebungen für **CsysOS**.

---

## 1. Technische Mindestanforderungen

CsysOS basiert auf der **x86-64-Architektur (`x86-64-v1` Baseline)** und nutzt einen Higher-Half-Kernel (`0xFFFFFFFF80000000`). Beim Bootvorgang prüft und aktiviert der Kernel-Loader folgende Hardware-Funktionen:

| Feature / Technologie | Technische Details | Erforderlich |
| :--- | :--- | :--- |
| **Architektur** | 64-Bit x86 (`AMD64` / `Intel 64`, Long Mode via `CPUID 0x80000001`) | Ja |
| **Boot-Schnittstelle** | Multiboot2-kompatibler Bootloader (z. B. GRUB2 via BIOS oder UEFI) | Ja |
| **Paging & Speicher** | PAE (Physical Address Extension) & 2-MiB-Huge-Pages (`PSE`) | Ja |
| **Speicherschutz** | **NX-Bit / XD-Bit** (`EFER.NXE`, Bit 11 im `MSR 0xC0000080`) | Ja |
| **Gleitkomma & SIMD** | Hardware-FPU, **SSE & SSE2** (`CR4.OSFXSR`, `CR4.OSXMMEXCPT`) | Ja |
| **CPU-Kerne** | Single-Core-Betrieb auf dem Bootstrap Processor (BSP); SMP-Support geplant | Min. 1 Kern |

---

## 2. Unterstützte Prozessoren

Grundsätzlich wird jeder 64-Bit-x86-Prozessor unterstützt, der ab ca. **2005/2006** erschienen ist (vorausgesetzt, das NX-/XD-Bit ist im BIOS/UEFI aktiviert).

### AMD Prozessoren
* **Desktop & Mobil:**
  * AMD Athlon 64 / Athlon 64 X2 / FX (ab 2003)
  * AMD Phenom / Phenom II
  * AMD FX-Serie (Bulldozer, Piledriver)
  * **AMD Ryzen** (alle Generationen: Ryzen 1000 bis Ryzen 9000+)
* **Server & Workstation:**
  * AMD Opteron (alle 64-Bit-Modelle)
  * **AMD EPYC** (alle Generationen)
  * AMD Ryzen Threadripper

### Intel Prozessoren
* **Desktop & Mobil:**
  * Intel Pentium 4 / Pentium D *(nur späte Modelle mit EM64T **und** XD-Bit, z. B. Prescott J-Stepping)*
  * **Intel Core 2** Duo / Quad / Extreme (ab 2006)
  * **Intel Core i3 / i5 / i7 / i9** (1. bis 14. Generation)
  * **Intel Core Ultra** (Series 1 & 2+)
  * Intel Celeron / Pentium (alle 64-Bit-Modelle ab Core-Architektur)
* **Server & Workstation:**
  * **Intel Xeon** (alle 64-Bit-Modelle ab ca. 2006)

---

## 3. Emulatoren & Virtuelle Maschinen

CsysOS wird primär in emulierten Umgebungen entwickelt und getestet. Folgende Plattformen werden unterstützt:

| Plattform | Unterstützung | Empfohlene Konfiguration / Hinweise |
| :--- | :--- | :--- |
| **QEMU** | Vollständig (Primäres Testziel) | `qemu-system-x86_64` (Standard-CPU `qemu64` oder `-cpu host`) |
| **KVM** | Vollständig (Ungetestet) | Hardware-beschleunigte Ausführung auf Linux-Hosts |
| **Bochs** | Vollständig (Ungetestet) | Muss mit `x86-64`- und `NX`-Support kompiliert sein |
| **VirtualBox** | Vollständig (Ungetestet) | Profil: *Other -> Other/Unknown (64-bit)*; PAE/NX aktivieren |
| **VMware** | Vollständig (Ungetestet) | Workstation Player / Pro / ESXi (64-Bit-Gastprofil) |
| **Hyper-V** | Unterstützt (Ungetestet) | Generation 1 oder Generation 2 (Secure Boot deaktivieren) |

---

## 4. Nicht unterstützte Plattformen

Folgende Architekturen und Systeme sind mit CsysOS **nicht** kompatibel:

* **Reine 32-Bit-x86-Prozessoren** (z. B. Intel i386, i486, Pentium I–III, frühe Pentium 4, AMD Athlon XP)
* **Frühe 64-Bit-CPUs ohne NX-Bit** (lösen beim Aktivieren von `EFER.NXE` einen `#GP` aus)
* **ARM / ARM64 (AArch64)** (z. B. Apple Silicon M1–M4, Raspberry Pi, Qualcomm Snapdragon)
* **RISC-V, MIPS, PowerPC** und andere Nicht-x86-Architekturen

---

## 5. Hinweis für BIOS / UEFI-Einstellungen (echte Hardware)

Beim Testen auf realer Hardware müssen folgende Optionen in der Firmware gesetzt sein:
1. **NX / XD-Bit (Execute Disable Bit):** Muss auf *Enabled* stehen (auf manchen Mainboards unter *CPU Configuration* zu finden).
2. **Secure Boot:** Muss auf *Disabled* stehen, solange kein signierter Bootloader verwendet wird.
