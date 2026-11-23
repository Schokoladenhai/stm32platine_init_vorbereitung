#pragma once

// Datentypen der Tabelleneinträge. Ein Typ pro Eintrag in table_entries.def.
//
// Regeln (werden in table.hpp per static_assert geprüft):
// - Nur einfache Werte (trivially copyable): keine Zeiger, keine Klassen mit Konstruktor-Logik.
// - Höchstens table::max_entry_size Byte, damit das Kopieren nur kurz die Interrupts sperrt.
// - Einheiten im Feldnamen (_a, _v, _c ...), Gleitkomma als float (der M4 hat nur eine
//   Single-Precision-FPU, double wäre langsam).

#include <cstdint>

namespace table {

// Fahrbefehl (Soll). Schreiber: die Kommunikations-Task bzw. die RC-Arbitrierung.
// Im alten NCU-Protokoll zwei Nachrichten: motor 0x11 (float, /control/velocity/target) und
// servo 0x10 (int16, /control/steering_angle/target). Die Kommunikations-Task rechnet um.
struct DriveCmd {
    // Soll-Geschwindigkeit in m/s, Vorzeichen = Richtung. task_drivetrain rechnet auf ERPM um
    // (braucht Polpaarzahl, Übersetzung und Raddurchmesser).
    float speed_mps = 0;
    // Lenkung normiert: -1 = voll links, 0 = Mitte, +1 = voll rechts.
    // task_drivetrain rechnet das mit Mitte und Grenzen auf den Servowert um.
    float steering = 0;
};

// Zustand des Antriebs (Ist). Schreiber: task_drivetrain.
struct DriveState {
    // Geschwindigkeit aus der Motordrehzahl (altes Protokoll: 0x21 velocity, float)
    float speed_mps = 0;
    // VESC-Telemetrie (aus den Status-Frames)
    int32_t erpm = 0;
    float current_a = 0;      // Motorstrom
    float duty = 0;           // -1..1
    float voltage_in_v = 0;   // Akkuspannung
    float current_in_a = 0;   // Strom aus dem Akku
    float temp_fet_c = 0;
    float temp_motor_c = 0;
    int32_t tacho = 0;
    // Zuletzt an den VESC-Servoausgang gesendete Lenkung (-1..1), es gibt keine Rückmeldung.
    // (altes Protokoll: 0x20 steering, int16)
    float steering = 0;
    // true, wenn kürzlich Status-Frames vom VESC kamen
    bool vesc_online = false;
};

// Beleuchtung (Soll). Schreiber: Kommunikations-Task. Leser: spätere Licht-Task (niedrige Priorität).
// Altes Protokoll: light 0x12, uint8 (/lights). Bedeutung der Bits noch offen.
struct LightCmd {
    uint8_t lights = 0;
};

struct Vec3 {
    float x = 0, y = 0, z = 0;
};

struct Quat {
    float x = 0, y = 0, z = 0, w = 1;
};

// Inertialsensor. Schreiber: spätere IMU-Task, Zeitstempel = Zeitpunkt der Messung.
// Altes Protokoll: 0x22 imu (gyro xyz, accel xyz, quat xyzw, je float = 40 Byte), wie sensor_msgs/Imu.
struct Imu {
    Vec3 gyro_rps;     // Drehrate in rad/s
    Vec3 accel_mps2;   // Beschleunigung in m/s²
    Quat orientation;  // Lage als Quaternion
};

// Fernsteuerung und Betriebsart. Schreiber: spätere RC-Task bzw. Arbitrierung.
// Altes Protokoll: 0x30 rc_state, 0x31 drive_mode (je uint8). Bedeutung der Werte noch offen.
struct Remote {
    uint8_t rc_state = 0;
    uint8_t drive_mode = 0;
};

}  // namespace table
