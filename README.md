# DriversHP

Driver para el lector de huellas dactilares del **HP EliteBook 830 G6**
(sensor Synaptics, USB ID `06CB:00B7`).

> ⚠️ **Estado: SCAFFOLD / TRABAJO EN PROGRESO**  
> El protocolo USB de este sensor (`tipo 0x0D51`) no ha sido documentado
> públicamente. El código en este repositorio proporciona la estructura
> completa de un driver libfprint 2.x, pero los comandos USB reales son
> marcadores de posición hasta que el protocolo sea documentado.
> Ver [`docs/protocol-notes.md`](docs/protocol-notes.md).

---

## Hardware objetivo

| Campo       | Valor                                             |
|-------------|---------------------------------------------------|
| Modelo      | HP EliteBook 830 G6 (también 840/850 G6)          |
| Sensor      | Synaptics, Inc. Fingerprint reader [HP G6]        |
| USB ID      | `06CB:00B7`                                       |
| Tipo sensor | `0x0D51` (auto-reportado por el dispositivo)      |
| Bus         | USB interno (no extraíble)                        |

Para confirmar que el hardware está presente:
```bash
lsusb | grep "06cb"
# Salida esperada:
# Bus 001 Device 004: ID 06cb:00b7 Synaptics, Inc. Fingerprint reader [HP G6]
```

---

## Por qué no existe soporte en los drivers existentes

El sensor `06CB:00B7` usa el tipo interno `0x0D51`, que es incompatible con
todos los drivers de código abierto conocidos:

| Driver                   | Por qué no funciona                                       |
|--------------------------|-----------------------------------------------------------|
| libfprint `synaptics`    | Soporta Prometheus MoH (00BD+); 00B7 está en lista negra |
| python-validity          | Tipo `0x0199` requerido; 5 intentos de parche fallaron    |
| synaTudor                | Solo soporta `06CB:00BE` (familia Tudor)                  |

El issue de upstream en libfprint es:
**https://gitlab.freedesktop.org/libfprint/libfprint/-/issues/274**

---

## Estructura del repositorio

```
DriversHP/
├── driver/
│   ├── synaptics-00b7.h   ← Constantes USB, tipos, declaraciones GObject
│   ├── synaptics-00b7.c   ← Implementación del driver (libfprint 2.x)
│   └── meson.build        ← Build file para integrar en libfprint
├── udev/
│   ├── 60-synaptics-00b7.rules  ← Reglas udev para el dispositivo
│   └── meson.build
├── docs/
│   ├── hardware.md        ← Especificaciones del hardware
│   ├── protocol-notes.md  ← Notas de ingeniería inversa y estado actual
│   └── building.md        ← Instrucciones de compilación paso a paso
├── tools/
│   └── capture-usb.sh     ← Script para capturar tráfico USB (Wireshark)
└── meson.build            ← Build system principal
```

---

## Instrucciones de instalación rápida

### 1. Instalar la regla udev (para reconocimiento del dispositivo)

```bash
sudo cp udev/60-synaptics-00b7.rules /lib/udev/rules.d/
sudo udevadm control --reload-rules && sudo udevadm trigger
```

### 2. Compilar e instalar el driver

El driver debe compilarse como parte del árbol fuente de libfprint.
Ver [`docs/building.md`](docs/building.md) para instrucciones completas.

---

## Cómo contribuir

La barrera principal es que el protocolo USB no está documentado.
Para avanzar se necesita:

1. **Capturar tráfico USB** mientras el driver de Windows está en uso
   (usar `tools/capture-usb.sh` o USBPcap en Windows).
2. **Analizar los captures** para identificar los comandos de inicialización,
   captura de huella y formato de datos.
3. **Implementar** los comandos en los bloques `TODO` de `driver/synaptics-00b7.c`.
4. **Probar** con `fprintd-enroll` y `fprintd-verify`.
5. **Contribuir upstream** a libfprint una vez que funcione.

Ver [`docs/protocol-notes.md`](docs/protocol-notes.md) para el estado actual
del conocimiento del protocolo.

---

## Licencia

LGPL-2.1-or-later (compatible con libfprint).
