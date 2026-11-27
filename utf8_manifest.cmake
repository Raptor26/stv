#[[[
  Встраивает в Windows-исполняемый файл манифест activeCodePage=UTF-8.

  Без манифеста узкий main() получает argv в ANSI-кодировке (например,
  CP1251), а строковые литералы в исходниках — в UTF-8. Из-за этого ctest
  не может запустить тесты Catch2 с кириллическими именами: фильтр,
  переданный в командной строке, не совпадает ни с одним тестом.
  Манифест переключает CRT процесса на UTF-8 (требуется Windows 10 1903+).

  На не-Windows платформах функция ничего не делает.

  Параметры:
    TARGET_NAME - имя существующей цели executable

  Пример:
    add_executable(my_test ...)
    stv_enable_utf8_manifest(my_test)
]]
include_guard(GLOBAL)

function(stv_enable_utf8_manifest TARGET_NAME)
  if(NOT WIN32)
    return()
  endif()

  # Проверка существования цели
  if(NOT TARGET ${TARGET_NAME})
    message(FATAL_ERROR "Target '${TARGET_NAME}' does not exist")
  endif()

  enable_language(RC)

  set(MANIFEST_FILE "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.manifest")
  file(
    WRITE "${MANIFEST_FILE}"
    [==[<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <assemblyIdentity version="1.0.0.0" name="stv.utf8.manifest"/>
  <application>
    <windowsSettings>
      <activeCodePage xmlns="http://schemas.microsoft.com/SMI/2019/WindowsSettings">UTF-8</activeCodePage>
    </windowsSettings>
  </application>
</assembly>
]==])

  # 1 - CREATEPROCESS_MANIFEST_RESOURCE_ID, 24 - RT_MANIFEST
  set(RC_FILE "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}_manifest.rc")
  file(WRITE "${RC_FILE}" "1 24 \"${MANIFEST_FILE}\"\n")

  target_sources(${TARGET_NAME} PRIVATE "${RC_FILE}")
endfunction()
