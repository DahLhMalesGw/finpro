// Nama & NPM Anggota Kelompok:
// 1. Muhammad Rafka Adiwiguna - 2606779470
// 2. Banyu Afif Rayyan - 2606778354
// 3. Muhammad Naufal Hafiy - 2606779445
// Kode Tugas: PA - Final Project: Electronic Appliance Simulation (Mixer)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_HISTORY 100
#define MAX_STR 50

typedef enum {
    MODE_OFF,
    MODE_READY,
    MODE_MIXING,
    MODE_TURBO,
    MODE_SAFETY_STOP
} MixerMode;

typedef enum {
    SAFE_OK,
    ERR_NO_BOWL,
    ERR_OVERLOAD_DOUGH
} SafetyStatus;

typedef union {
    int speed_level;      
    int turbo_power_watt;
} ActiveSetting;

typedef struct {
    char name[MAX_STR];
    int base_power_watts;
    MixerMode mode;
    ActiveSetting setting;
    int remaining_time; 
    int current_run_time; 
    SafetyStatus safety;
    bool is_bowl_attached;
    int dough_weight_grams;
} Mixer;

typedef struct {
    char mode_name[MAX_STR];
    int setting_val;
    int duration_seconds;
} UsageRecord;

const char *MODE_NAMES[] = {
    "OFF",
    "READY",
    "MIXING",
    "TURBO",
    "SAFETY STOP"
};

void initMixer(Mixer *m);
void displayStatus(const Mixer *m);
void togglePower(Mixer *m);
void setSpeedAndDuration(Mixer *m);
void activateTurbo(Mixer *m);
void configurePhysicalState(Mixer *m);
bool validateSafety(Mixer *m);
void runOneSecond(Mixer *m, UsageRecord history[], int *history_count);
void recordHistory(UsageRecord history[], int *count, const Mixer *m);
void displayUsageStats(const UsageRecord history[], int count, int power_watts);
int getValidatedInt(const char *prompt, int min, int max);

int main(void) {
    Mixer myMixer;
    UsageRecord history[MAX_HISTORY];
    int historyCount = 0;
    int choice = -1;

    initMixer(&myMixer);

    while (choice != 0) {
        displayStatus(&myMixer);
        printf("\n=== PANEL KONTROL MIXER ===\n");
        printf("1. Tombol Power (ON/OFF)\n");
        printf("2. Atur Kecepatan (1-5) & Durasi\n");
        printf("3. Tombol Turbo\n");
        printf("4. Kondisi Fisik (Mangkuk & Berat Adonan)\n");
        printf("5. Jalankan 1 Detik (Simulasi Waktu)\n");
        printf("6. Lihat Riwayat & Statistik Energi\n");
        printf("0. Keluar Program\n");

        choice = getValidatedInt("Pilih menu (0-6): ", 0, 6);

        switch (choice) {
            case 1:
                togglePower(&myMixer);
                break;
            case 2:
                setSpeedAndDuration(&myMixer);
                break;
            case 3:
                activateTurbo(&myMixer);
                break;
            case 4:
                configurePhysicalState(&myMixer);
                break;
            case 5:
                runOneSecond(&myMixer, history, &historyCount);
                break;
            case 6:
                displayUsageStats(history, historyCount, myMixer.base_power_watts);
                break;
            case 0:
                printf("Keluar dari simulasi...\n");
                break;
        }
    }

    return 0;
}

void initMixer(Mixer *m) {
    printf("=== SETUP AWAL MIXER ===\n");
    printf("Masukkan nama/merk mixer: ");
    fgets(m->name, MAX_STR, stdin);
    m->name[strcspn(m->name, "\n")] = 0;

    m->base_power_watts = getValidatedInt("Masukkan daya listrik mixer (100 - 1500 Watt): ", 100, 1500);

    m->mode = MODE_OFF;
    m->setting.speed_level = 0;
    m->remaining_time = 0;
    m->current_run_time = 0;
    m->safety = SAFE_OK;
    m->is_bowl_attached = true;
    m->dough_weight_grams = 0;
}

void displayStatus(const Mixer *m) {
    printf("\n----------------------------------------\n");
    printf("Status Mixer : %s (%d W)\n", m->name, m->base_power_watts);
    printf("Mode         : %s\n", MODE_NAMES[m->mode]);
    
    if (m->mode == MODE_MIXING) {
        printf("Kecepatan    : Level %d\n", m->setting.speed_level);
    } else if (m->mode == MODE_TURBO) {
        printf("Daya Turbo   : %d W\n", m->setting.turbo_power_watt);
    }
    
    printf("Sisa Waktu   : %d detik\n", m->remaining_time);
    printf("Mangkuk      : %s | Beban Adonan: %d gram\n", 
           m->is_bowl_attached ? "Terpasang" : "TIDAK TERPASANG", 
           m->dough_weight_grams);
    printf("Keamanan     : %s\n", m->safety == SAFE_OK ? "OK" : "TIDAK AMAN");
    printf("----------------------------------------\n");
}

void togglePower(Mixer *m) {
    if (m->mode == MODE_OFF) {
        m->mode = MODE_READY;
        m->safety = SAFE_OK;
        printf("Mixer dinyalakan. Status sekarang: READY.\n");
    } else {
        m->mode = MODE_OFF;
        m->setting.speed_level = 0;
        m->remaining_time = 0;
        m->current_run_time = 0;
        m->safety = SAFE_OK;
        printf("Mixer dimatikan. Status sekarang: OFF.\n");
    }
}

void setSpeedAndDuration(Mixer *m) {
    if (m->mode == MODE_OFF) {
        printf("Gagal, nyalakan mixer dulu\n");
        return;
    }
    if (m->mode == MODE_SAFETY_STOP) {
        printf("Gagal! Mixer sedang SAFETY STOP\n");
        return;
    }


    int speed = getValidatedInt("Masukkan level kecepatan (1-5): ", 1, 5);

    int duration = getValidatedInt("Masukkan durasi mixing dalam detik (1-300): ", 1, 300);

    m->mode = MODE_MIXING;
    m->setting.speed_level = speed;
    m->remaining_time = duration;
    m->current_run_time = 0;

    if (validateSafety(m)) {
        printf("Mixer mulai berjalan pada kecepatan %d selama %d detik.\n", speed, duration);
    }
}

void activateTurbo(Mixer *m) {
    if (m->mode == MODE_OFF) {
        printf("Gagal, nyalakan mixer terlebih dahulu!\n");
        return;
    }
    if (m->mode == MODE_SAFETY_STOP) {
        printf("Gagal! Mixer sedang dalam kondisi SAFETY STOP. Perbaiki kondisi fisik terlebih dahulu.\n");
        return;
    }

    int duration = getValidatedInt("Masukkan durasi mode Turbo dalam detik (1-30): ", 1, 30);

    m->mode = MODE_TURBO;
    m->setting.turbo_power_watt = m->base_power_watts + 150;
    m->remaining_time = duration;
    m->current_run_time = 0;

    if (validateSafety(m)) {
        printf("Mode TURBO aktif pada daya %d W selama %d detik.\n",
               m->setting.turbo_power_watt, m->remaining_time);
    }
}

void configurePhysicalState(Mixer *m) {
    int bowl_choice = getValidatedInt("Apakah mangkuk terpasang? (1 = Ya, 0 = Tidak): ", 0, 1);
    m->is_bowl_attached = (bowl_choice == 1);

    m->dough_weight_grams = getValidatedInt("Masukkan berat adonan saat ini (0 - 3000 gram): ", 0, 3000);

    printf("Kondisi fisik diperbarui: Mangkuk %s, Berat Adonan %d gram.\n",
           m->is_bowl_attached ? "Terpasang" : "Tidak Terpasang",
           m->dough_weight_grams);

    // Jika sebelumnya mixer berhenti karena SAFETY STOP, cek apakah kondisi sekarang sudah aman
    if (m->mode == MODE_SAFETY_STOP) {
        if (validateSafety(m)) {
            m->mode = MODE_READY;
            m->remaining_time = 0;
            m->current_run_time = 0;
            printf("Kondisi fisik sudah aman. Mixer kembali ke status READY.\n");
        }
    } else if (m->mode == MODE_MIXING || m->mode == MODE_TURBO) {
        // Jika diubah saat mixer sedang berjalan, langsung periksa ulang keamanannya
        validateSafety(m);
    }
}

bool validateSafety(Mixer *m) {
    // Kondisi Keamanan 1: Mangkuk wajib terpasang
    if (!m->is_bowl_attached) {
        m->safety = ERR_NO_BOWL;
        if (m->mode == MODE_MIXING || m->mode == MODE_TURBO) {
            m->mode = MODE_SAFETY_STOP;
            m->remaining_time = 0;
        }
        printf("[PERINGATAN KEAMANAN] Mangkuk tidak terpasang! Mixer tidak dapat beroperasi.\n");
        return false;
    }

    // Kondisi Keamanan 2: Adonan berat (> 1000 gram) tidak boleh memakai kecepatan > 3 atau mode Turbo
    if ((m->mode == MODE_MIXING && m->dough_weight_grams > 1000 && m->setting.speed_level > 3) ||
        (m->mode == MODE_TURBO && m->dough_weight_grams > 1000)) {
        m->safety = ERR_OVERLOAD_DOUGH;
        m->mode = MODE_SAFETY_STOP;
        m->remaining_time = 0;
        printf("[PERINGATAN KEAMANAN] Adonan terlalu berat (> 1000g) untuk kecepatan ini! Mixer dihentikan.\n");
        return false;
    }

    m->safety = SAFE_OK;
    return true;
}

void runOneSecond(Mixer *m, UsageRecord history[], int *history_count) {
    if (m->mode != MODE_MIXING && m->mode != MODE_TURBO) {
        printf("Mixer tidak sedang berjalan.\n");
        return;
    }

    
    if (!validateSafety(m)) {
        return;
    }

    
    m->remaining_time--;
    m->current_run_time++;
    printf("Sisa waktu: %d detik\n", m->remaining_time);

    
    if (m->remaining_time == 0) {
        recordHistory(history, history_count, m);
        m->mode = MODE_READY;
        printf("Selesai! Mixer kembali READY.\n");
    }
}


void recordHistory(UsageRecord history[], int *count, const Mixer *m) {
    if (*count >= MAX_HISTORY) {
        printf("Riwayat penuh, sesi tidak dicatat.\n");
        return;
    }

    // Simpan data sesi ke slot kosong berikutnya
    strcpy(history[*count].mode_name, MODE_NAMES[m->mode]);
    if (m->mode == MODE_TURBO) {
        history[*count].setting_val = m->setting.turbo_power_watt;
    } else {
        history[*count].setting_val = m->setting.speed_level;
    }
    history[*count].duration_seconds = m->current_run_time;

    // Jumlah catatan bertambah 1
    (*count)++;

}

void displayUsageStats(const UsageRecord history[], int count, int power_watts) {
     if (count == 0) {
        printf("Belum ada riwayat penggunaan.\n");
        return;
    }

    int total_time = 0;
    double total_kwh = 0;

    printf("\n=== RIWAYAT PENGGUNAAN ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s | Setting: %d | Durasi: %d detik\n",
               i + 1, history[i].mode_name, history[i].setting_val, history[i].duration_seconds);

        
        int daya = power_watts;
        if (strcmp(history[i].mode_name, "TURBO") == 0) {
            daya = history[i].setting_val;
        }

        // Energi (kWh) = Daya (W) x Waktu (detik) / 3.600.000
        total_time += history[i].duration_seconds;
        total_kwh += (double) daya * history[i].duration_seconds / 3600000.0;
    }

    printf("--------------------------\n");
    printf("Total waktu    : %d detik\n", total_time);
    printf("Estimasi energi: %.6f kWh\n", total_kwh);
}


int getValidatedInt(const char *prompt, int min, int max) {
    int input;

    while (true) {
        printf("%s", prompt);

        if (scanf("%d", &input) == 1) {
            if (input >= min && input <= max) {
                while (getchar() != '\n');
                return input;
            }
        }

        printf("Invalid input\n");

        while (getchar() != '\n') {
        

        }
    }

}