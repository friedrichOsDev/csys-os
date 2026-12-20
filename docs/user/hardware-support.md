# CsysOS Hardware-Support (Hardware Compatibility List)

Dieses Dokument listet alle unterstützten und geplanten Hardware-Komponenten, Schnittstellen und Treiber für **CsysOS** auf.

> **Status-Legende:**
> * ✅ **Unterstützt:** Treiber implementiert und funktionsfähig
> * 🚧 **In Arbeit:** Aktive Entwicklung / Teilweise funktionsfähig
> * 📋 **Geplant:** Für zukünftige Versionen vorgesehen
> * ❌ **Nicht geplant:** Wird aktuell nicht unterstützt

---

## 1. System-Basis & Bus-Systeme

| Komponente / Schnittstelle | Standard / Spezifikation | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **Firmware-Schnittstelle** | BIOS (Legacy) / UEFI (via GRUB2) | ✅ Unterstützt | Multiboot2-Protokoll |
| **Interrupt-Controller** | Legacy PIC (8259) | 📋 Geplant | |
| **Interrupt-Controller** | APIC / IOAPIC | 📋 Geplant | Erforderlich für SMP / Multicore |
| **System-Timer** | PIT (8253/8254) | 📋 Geplant | |
| **System-Timer** | HPET / APIC Timer | 📋 Geplant | |
| **Bus-Enumeration** | PCI / PCI Express (PCIe) | 📋 Geplant | Configuration Space Access |
| **Power Management** | ACPI (Tabellen-Parsing / Shutdown) | 📋 Geplant | MADT, FADT, RSDP |

---

## 2. Grafik & Anzeige

| Komponente / Schnittstelle | Standard / Spezifikation | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **Textmodus** | VGA Text Mode (`80x25`) | 📋 Geplant | Legacy BIOS Fallback |
| **Framebuffer** | Linear Framebuffer (VBE / GOP) | 📋 Geplant | Übergeben via Multiboot2-Tags |
| **Virtuelle GPU** | Bochs VBE / QEMU StdVGA | 📋 Geplant | |
| **Virtuelle GPU** | VirtIO-GPU | 📋 Geplant | |
| **Dedizierte / Integrierte GPUs** | Intel HD / AMD / NVIDIA | ❌ Nicht geplant | Nutzt generischen Framebuffer |

---

## 3. Eingabegeräte (HID)

| Gerätetyp | Standard / Schnittstelle | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **Tastatur** | PS/2 Keyboard (Controller 8042) | 📋 Geplant | Scancode Set 1 / Set 2 |
| **Maus** | PS/2 Mouse | 📋 Geplant | |
| **USB HID** | USB Tastatur & Maus | 📋 Geplant | Erfordert USB-Host-Controller |

---

## 4. Massenspeicher & Dateisysteme

### Speicher-Controller

| Controller / Schnittstelle | Standard / Spezifikation | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **IDE / PATA** | Legacy ATA (PIO / DMA) | 📋 Geplant | Gut für erste Tests in QEMU |
| **SATA** | AHCI | 📋 Geplant | Standard für moderne SATA-SSDs/HDDs |
| **NVMe** | NVM Express (PCIe) | 📋 Geplant | |
| **Virtuelle Laufwerke** | VirtIO-Blk | 📋 Geplant | |

### Partitionierung & Dateisysteme

| Format | Typ | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **MBR / GPT** | Partitionstabelle | 📋 Geplant | |
| **FAT12 / FAT16 / FAT32** | Dateisystem | 📋 Geplant | EFI-Systempartition & Austausch |
| **ext2 / ext4** | Dateisystem | 📋 Geplant | |
| **Virtual File System (VFS)** | Kernel-Abstraktion | 📋 Geplant | Einheitliche Datei-Schnittstelle |

---

## 5. USB-Host-Controller

| Standard | Spezifikation | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **USB 1.1** | UHCI / OHCI | ❌ Nicht geplant | Veraltet |
| **USB 2.0** | EHCI | 📋 Geplant | |
| **USB 3.x** | xHCI | 📋 Geplant | Deckt USB 1.1 bis 3.x ab |

---

## 6. Netzwerk (Ethernet & WLAN)

| Gerätetyp / Chipset | Schnittstelle | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **Virtuelles Netzwerk** | VirtIO-Net | 📋 Geplant | Empfohlen für QEMU/KVM |
| **Emulierte Netzwerkkarte** | Intel e1000 / e1000e | 📋 Geplant | Standard in QEMU & VirtualBox |
| **Emulierte Netzwerkkarte** | Realtek RTL8139 / RTL8169 | 📋 Geplant | |
| **WLAN (Wi-Fi)** | IEEE 802.11 (Intel / Realtek / Broadcom) | ❌ Nicht geplant | Hohe Komplexität / Firmware-Blobs |

---

## 7. Audio & Debugging

| Komponente | Standard / Schnittstelle | Status | Hinweise |
| :--- | :--- | :--- | :--- |
| **Serielle Schnittstelle** | UART (COM1 `0x3F8`) | 📋 Geplant | Essenziell für Kernel-Logs in QEMU |
| **System-Lautsprecher** | PC Speaker (PIT Kanal 2) | 📋 Geplant | Einfache Signaltöne |
| **Soundkarten** | Intel HDA / AC'97 | ❌ Nicht geplant | |