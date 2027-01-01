cmake_minimum_required(VERSION 3.16)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain")
endif()
project(Tilawah C)
include("${VITASDK}/share/vita.cmake" REQUIRED)
set(VITA_APP_NAME "Tilawah")
set(VITA_TITLEID "TLWH00001")
set(VITA_VERSION "01.50")
set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS} -d PARENTAL_LEVEL=1")
add_executable(Tilawah main.c ../src/app.c)
target_include_directories(Tilawah PRIVATE ../src)
target_compile_definitions(Tilawah PRIVATE SCALE=2)
target_compile_options(Tilawah PRIVATE -O2 -Wall -Wno-misleading-indentation -Wno-format-truncation)
target_link_libraries(Tilawah vita2d SceDisplay_stub SceGxm_stub SceSysmodule_stub SceCtrl_stub SceTouch_stub SceAudio_stub SceCommonDialog_stub ScePower_stub SceAppMgr_stub  m)
vita_create_self(eboot.bin Tilawah)
vita_create_vpk(Tilawah.vpk ${VITA_TITLEID} eboot.bin VERSION ${VITA_VERSION} NAME ${VITA_APP_NAME}
  FILE quran.dat quran.dat
  FILE ../contoh.mur contoh.mur
  FILE sce_sys/icon0.png sce_sys/icon0.png
  FILE sce_sys/pic0.png sce_sys/pic0.png
  FILE sce_sys/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE sce_sys/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
  FILE sce_sys/livearea/contents/template.xml sce_sys/livearea/contents/template.xml)
