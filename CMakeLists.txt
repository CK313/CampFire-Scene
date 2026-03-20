
  cmake_minimum_required(VERSION 3.16)

  set(PROJ_NAME CampfireScene)
  project(${PROJ_NAME} LANGUAGES C CXX)

  set(CMAKE_CXX_STANDARD 11)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_CXX_EXTENSIONS OFF)

  add_executable(${PROJ_NAME}
      ${PROJECT_SOURCE_DIR}/main.cpp

      ${PROJECT_SOURCE_DIR}/src/app.cpp
      ${PROJECT_SOURCE_DIR}/src/camera.cpp
      ${PROJECT_SOURCE_DIR}/src/geometry.cpp
      ${PROJECT_SOURCE_DIR}/src/geometry_manager.cpp
      ${PROJECT_SOURCE_DIR}/src/scene_node.cpp
      ${PROJECT_SOURCE_DIR}/src/texture_manager.cpp
      ${PROJECT_SOURCE_DIR}/src/particle_system.cpp
      ${PROJECT_SOURCE_DIR}/src/scene_builder.cpp
      ${PROJECT_SOURCE_DIR}/src/lighting.cpp
      ${PROJECT_SOURCE_DIR}/src/input_handler.cpp

      ${PROJECT_SOURCE_DIR}/include/app.h
      ${PROJECT_SOURCE_DIR}/include/camera.h
      ${PROJECT_SOURCE_DIR}/include/geometry.h
      ${PROJECT_SOURCE_DIR}/include/geometry_manager.h
      ${PROJECT_SOURCE_DIR}/include/scene_node.h
      "out/texture_manager.h"
      ${PROJECT_SOURCE_DIR}/include/particle_system.h
      ${PROJECT_SOURCE_DIR}/include/scene_builder.h
      ${PROJECT_SOURCE_DIR}/include/lighting.h
      ${PROJECT_SOURCE_DIR}/include/input_handler.h
   "include/texture_manager.h")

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
  # Course libraries
  # -------------------------
  set(LIBRARY_PATH "D:/Nipissing university/3D computer Graphics/Final Project/libraries"
      CACHE PATH "Path to course libraries folder")

  target_include_directories(${PROJ_NAME} PRIVATE
      ${LIBRARY_PATH}/include
  )

  if(WIN32)
      find_library(GLEW_LIBRARY NAMES glew32s glew32 HINTS ${LIBRARY_PATH}/lib REQUIRED)
      find_library(GLUT_LIBRARY NAMES freeglut glut   HINTS ${LIBRARY_PATH}/lib REQUIRED)
      find_library(SOIL_LIBRARY NAMES SOIL             HINTS ${LIBRARY_PATH}/lib REQUIRED)

      target_link_libraries(${PROJ_NAME} PRIVATE
          ${GLEW_LIBRARY}
          ${GLUT_LIBRARY}
          ${SOIL_LIBRARY}
      )

      foreach(dll freeglut.dll glew32.dll glfw3.dll)
          if(EXISTS "${LIBRARY_PATH}/bin/${dll}")
              add_custom_command(TARGET ${PROJ_NAME} POST_BUILD
                  COMMAND ${CMAKE_COMMAND} -E copy_if_different
                          "${LIBRARY_PATH}/bin/${dll}"
                          "$<TARGET_FILE_DIR:${PROJ_NAME}>"
                  COMMENT "Copying ${dll}")
          endif()
      endforeach()

      # Copy textures folder to build output so the exe can find them
      add_custom_command(TARGET ${PROJ_NAME} POST_BUILD
          COMMAND ${CMAKE_COMMAND} -E copy_directory
                  "${PROJECT_SOURCE_DIR}/textures"
                  "$<TARGET_FILE_DIR:${PROJ_NAME}>/textures"
          COMMENT "Copying textures folder")

      set_target_properties(${PROJ_NAME} PROPERTIES DEBUG_POSTFIX _d)
  else()
      find_library(GLEW_LIBRARY NAMES GLEW REQUIRED)
      find_library(GLUT_LIBRARY NAMES glut GLUT freeglut REQUIRED)
      find_library(SOIL_LIBRARY NAMES SOIL SOIL2 REQUIRED)

      target_link_libraries(${PROJ_NAME} PRIVATE
          ${GLEW_LIBRARY}
          ${GLUT_LIBRARY}
          ${SOIL_LIBRARY}
      )
  endif()

  if(MSVC)
      target_compile_options(${PROJ_NAME} PRIVATE /W3)
  else()
      target_compile_options(${PROJ_NAME} PRIVATE -Wall -Wextra)
  endif()

  message(STATUS "============================================")
  message(STATUS "Project    : ${PROJ_NAME}")
  message(STATUS "Library    : ${LIBRARY_PATH}")
  message(STATUS "============================================")