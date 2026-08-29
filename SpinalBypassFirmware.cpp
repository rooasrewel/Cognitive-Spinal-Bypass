#include <iostream>
#include <cmath>
#include <cstring>

#define REG_INPUT_NEURAL_DATA  0x40012000
#define REG_OUTPUT_STIM_CMD    0x4001200C
#define REG_POWER_MODE_ADDR    0x40002014

class CognitiveSpinalBypassFirmware {
private:
    float current_battery_percentage;
    const float max_isometric_force = 150.0f;
    const float max_natural_slope = 1.0f;

public:
    CognitiveSpinalBypassFirmware() {
        current_battery_percentage = 100.0f;
    }

    // 🔒 الحل الهندسي: الدالة تقع الآن في النطاق العام (Public) لتسمح بالاستدعاء من دالة main
    void execute_firmware_loop(float raw_microvolt_pulse, float battery_level, int walking_minutes, float muscle_slope) {
        
        std::cout << "[Firmware Clock Cycle]: Intercepting Node Input..." << std::endl;
        
        if (muscle_slope > max_natural_slope) {
            std::cout << "  [ALARM] Acute Neurological Spasm Detected! Slope Trigger: " << muscle_slope << std::endl;
            std::cout << "  [HARDWARE MUTING] Register 0x" << std::hex << REG_OUTPUT_STIM_CMD << " Forced to 0.0000 mV" << std::endl;
            std::cout << "  [SAFETY] Exoskeleton Transitioned to Impact-Damping Mode." << std::endl;
            return;
        }

        float efferent_voltage = std::abs(raw_microvolt_pulse * 0.1220f);
        float exoskeleton_motor_boost = 0.0f;
        std::string system_mode = "HIGH_PERFORMANCE_ACTIVE";

        if (battery_level <= 20.0f) {
            system_mode = "SUPER_ECO_SLEEP_MODE";
            efferent_voltage *= 0.50f;
            exoskeleton_motor_boost = 100.0f;
            std::cout << "  [BATTERY LOW] Throttling Wireless Telemetry. Power Mode Register: " << system_mode << std::endl;
        } 
        else if (walking_minutes > 10) {
            system_mode = "ARTIFICIAL_FATIGUE_CUSHION";
            efferent_voltage *= 0.50f;
            exoskeleton_motor_boost = 40.0f;
            std::cout << "  [FATIGUE GUARD] Throttling Duty Cycle. Exoskeleton Motor Boost: +" << exoskeleton_motor_boost << "%" << std::endl;
        }

        float excitation_signal = efferent_voltage * 5.0f;
        if (excitation_signal > 1.0f) excitation_signal = 1.0f;
        if (excitation_signal < 0.0f) excitation_signal = 0.0f;

        float generated_force_newtons = excitation_signal * max_isometric_force;
        float ankle_angle = excitation_signal * 12.2f;
        float knee_angle = (efferent_voltage > 0) ? (450.0f / 700.0f) * 15.0f : 0.0f;

        std::cout << "  [SUCCESS] Writing to Output Register 0x" << std::hex << REG_OUTPUT_STIM_CMD << " Value: " << efferent_voltage << " mV" << std::endl;
        std::cout << "  [KINEMATICS] Coordinated Trajectory -> Ankle Angle: " << ankle_angle << " deg | Knee Flexion: " << knee_angle << " deg" << std::endl;
        std::cout << "  [ACTUATION] Stanford Muscle Force: " << generated_force_newtons << " N | Exoskeleton Boost: +" << exoskeleton_motor_boost << "%" << std::endl;
    }
};

int main() {
    CognitiveSpinalBypassFirmware spinal_firmware;
    
    std::cout << "======================================================================" << std::endl;
    std::cout << "--- السيناريو 1: محاكاة نبضة مشي طبيعية ومنتظمة في العتاد الصلب ---" << std::endl;
    spinal_firmware.execute_firmware_loop(1.10f, 85.0f, 5, 0.15f);
    
    std::cout << "\n----------------------------------------------------------------------\n" << std::endl;
    std::cout << "--- السيناريو 2: حدوث تشنج عصبي مفاجئ (Spasm) في العتاد الصلب ---" << std::endl;
    spinal_firmware.execute_firmware_loop(1.10f, 80.0f, 6, 2.85f);
    
    return 0;
}
