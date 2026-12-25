import csv
from datetime import datetime

SITE_ID = "NH16-CURVE-04"
ADVISORY_SPEED = 40.0
WARNING_THRESHOLD = 42.0

test_scenarios = [
    ("Two-Wheeler (Compliant)", [34.2, 35.0, 34.8]),
    ("Car (Overspeeding)", [58.5, 59.1, 58.8]),
    ("Heavy Truck (Compliant)", [31.0, 30.5, 31.2]),
    ("SUV (Night Overspeed)", [67.4, 68.0, 67.2]),
    ("Sensor Noise / Glitch", [0.0, 245.0, -1.0]),
]

def evaluate_vehicle(readings):
    valid = [r for r in readings if 5.0 <= r <= 180.0]
    if not valid:
        return None, "FAILSAFE", "CAUTION: SHARP CURVE", "OFF (MAINTENANCE FLAG)"
    filtered_speed = sorted(valid)[len(valid) // 2]
    if filtered_speed > WARNING_THRESHOLD:
        return filtered_speed, "OVERSPEED", f"{int(filtered_speed)} KM/H - SLOW DOWN", "FLASHING (2 Hz)"
    return filtered_speed, "NORMAL", f"{int(filtered_speed)} KM/H - SAFE SPEED", "OFF"

print(f"=== RURALSAFE BENCH SIMULATION ({SITE_ID} | Advisory: {ADVISORY_SPEED} km/h) ===\n")
with open("sample_serial_log.csv", "w", newline="") as out:
    writer = csv.writer(out)
    writer.writerow(["Timestamp", "Site_ID", "Scenario", "Filtered_Speed_kmh", "System_State", "LED_Display", "Amber_Beacon"])
    for scenario, readings in test_scenarios:
        speed, state, display_msg, beacon = evaluate_vehicle(readings)
        ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        speed_str = f"{speed:.1f}" if speed is not None else "INVALID"
        print(f"[{scenario}] -> Speed: {speed_str} km/h | State: {state} | Display: '{display_msg}' | Beacon: {beacon}")
        writer.writerow([ts, SITE_ID, scenario, speed_str, state, display_msg, beacon])
print("\nSaved reproducible test output to sample_serial_log.csv")
