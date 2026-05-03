#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>
#include <android/log.h>
#include <string.h>

#include "zygisk.hpp"

using zygisk::Api;
using zygisk::AppSpecializeArgs;

// Ganti "SystemOptimizer" dengan nama samaran agar tidak mencurigakan di log
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, "SystemOptimizer", __VA_ARGS__)

class MyModule : public zygisk::ModuleBase {
public:
    void onLoad(Api *api, JNIEnv *env) override {
        this->api = api;
        this->env = env;
    }

    void preAppSpecialize(AppSpecializeArgs *args) override {
        const char *process = env->GetStringUTFChars(args->nice_name, nullptr);
        
        // LOGIKA FILTER: Hanya aktif jika yang dibuka adalah Free Fire
        if (process && strcmp(process, "com.dts.freefireth") == 0) {
            LOGD("Free Fire terdeteksi. Memulai modul pengintip...");
            
            // Di sini kita TIDAK mematikan upload data agar tidak di-ban
            // Kita hanya membiarkan modul tetap menempel di memori game
        } else {
            // Jika bukan Free Fire, modul langsung menutup diri agar hemat RAM
            api->setOption(zygisk::Option::DLCLOSE_MODULE_LIBRARY);
        }
        
        env->ReleaseStringUTFChars(args->nice_name, process);
    }

    void postAppSpecialize(const zygisk::AppSpecializeArgs *args) override {
        // Ini dijalankan SETELAH game terbuka sepenuhnya
        // Di sinilah nanti kita masukkan fungsi Read Memory untuk ESP
    }

private:
    Api *api;
    JNIEnv *env;
};

REGISTER_ZYGISK_MODULE(MyModule)
