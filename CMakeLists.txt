  # Copyright (c)
  #     2021 Sharjeel Ali <sharjeelali@cmail.carleton.ca>
  #     2016 Doran Nussbaum <nussbaum@scs.carleton.ca>

  cmake_minimum_required(VERSION 3.16)

  # -------------------------
  # Project
  # -------------------------
  set(PROJ_NAME Assignment2)
  project(${PROJ_NAME} LANGUAGES C CXX)

  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_CXX_EXTENSIONS OFF)

  # -------------------------
  # Shader files (listed for IDE visibility only — NOT compiled)
  # -------------------------
  set(SHADER_FILES
      ${PROJECT_SOURCE_DIR}/Resources/colorShader.vert
      ${PROJECT_SOURCE_DIR}/Resources/colorShader.frag
      ${PROJECT_SOURCE_DIR}/Resources/shaderGouraud.vert
      ${PROJECT_SOURCE_DIR}/Resources/shaderGouraud.frag
      ${PROJECT_SOURCE_DIR}/Resources/shaderPhong.vert
      ${PROJECT_SOURCE_DIR}/Resources/shaderPhong.frag
  )
  set_source_files_properties(${SHADER_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)

  # -------------------------
  # Sources
  # -------------------------
  add_executable(${PROJ_NAME}
      ${PROJECT_SOURCE_DIR}/main.cpp
      ${PROJECT_SOURCE_DIR}/src/camera.cpp
      ${PROJECT_SOURCE_DIR}/include/camera.h
      ${SHADER_FILES}
  )

  target_include_directories(${PROJ_NAME} PRIVATE
      ${PROJECT_SOURCE_DIR}/src
      ${PROJECT_SOURCE_DIR}/include
  )

  # -------------------------
  # OpenGL
  # -------------------------
  find_package(OpenGL REQUIRED)
  target_link_libraries(${PROJ_NAME} PRIVATE OpenGL::GL)

  # -------------------------
  # Local 3rd-party libraries
  # -------------------------
  set(LIBRARY_PATH "D:/Nipissing university/3D computer Graphics/libraries" CACHE PATH "Path to the provided libraries
  folder")

  target_include_directories(${PROJ_NAME} PRIVATE
      ${LIBRARY_PATH}/include
  )

  # -------------------------
  # GLEW / GLFW / SOIL
  # -------------------------
  if(WIN32)
      find_library(GLEW_LIBRARY  NAMES glew32s glew32  HINTS ${LIBRARY_PATH}/lib REQUIRED)
      find_library(GLFW_LIBRARY  NAMES glfw3           HINTS ${LIBRARY_PATH}/lib REQUIRED)
      find_library(SOIL_LIBRARY  NAMES SOIL            HINTS ${LIBRARY_PATH}/lib REQUIRED)

      target_link_libraries(${PROJ_NAME} PRIVATE
          ${GLEW_LIBRARY}
          ${GLFW_LIBRARY}
          ${SOIL_LIBRARY}
      )

      foreach(dll glfw3.dll glew32.dll)
          if(EXISTS "${LIBRARY_PATH}/lib/${dll}")
              add_custom_command(TARGET ${PROJ_NAME} POST_BUILD
                  COMMAND ${CMAKE_COMMAND} -E copy_if_different
                          "${LIBRARY_PATH}/lib/${dll}"
                          "$<TARGET_FILE_DIR:${PROJ_NAME}>"
                  COMMENT "Copying ${dll} to output directory"
              )
              message(STATUS "Found ${dll} in lib folder - will copy to output")
          else()
              message(WARNING "${dll} not found in ${LIBRARY_PATH}/lib")
          endif()
      endforeach()

      set_target_properties(${PROJ_NAME} PROPERTIES DEBUG_POSTFIX _d)

  else()
      find_library(GLEW_LIBRARY NAMES GLEW REQUIRED)
      find_library(GLFW_LIBRARY NAMES glfw3 glfw REQUIRED)
      find_library(SOIL_LIBRARY NAMES SOIL SOIL2 REQUIRED)

      target_link_libraries(${PROJ_NAME} PRIVATE
          ${GLEW_LIBRARY}
          ${GLFW_LIBRARY}
          ${SOIL_LIBRARY}
      )
  endif()

  # -------------------------
  # Helpful warnings
  # -------------------------
  if(MSVC)
      target_compile_options(${PROJ_NAME} PRIVATE /W3)
  else()
      target_compile_options(${PROJ_NAME} PRIVATE -Wall -Wextra -Wpedantic)
  endif()

  # -------------------------
  # Debug output
  # -------------------------
  message(STATUS "============================================")
  message(STATUS "Project: ${PROJ_NAME}")
  message(STATUS "Library Path: ${LIBRARY_PATH}")
  message(STATUS "GLEW Library: ${GLEW_LIBRARY}")
  message(STATUS "GLFW Library: ${GLFW_LIBRARY}")
  message(STATUS "SOIL Library: ${SOIL_LIBRARY}")
  message(STATUS "Build Output: $<TARGET_FILE_DIR:${PROJ_NAME}>")
  message(STATUS "============================================")