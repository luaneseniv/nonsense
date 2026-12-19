# CMAKE ENGINE


add_library(${ENGINE_TARGET_NAME} STATIC
	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Application.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Application.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/World.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/World.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Object.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Object.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Actor.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Actor.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/AssetManager.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/AssetManager.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Core.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Core.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/Logger.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/Logger.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/MathUtility.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/MathUtility.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/framework/PhysicsSystem.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/framework/PhysicsSystem.cpp

	${CMAKE_CURRENT_SOURCE_DIR}/include/EntryPoint.h
	${CMAKE_CURRENT_SOURCE_DIR}/src/EntryPoint.cpp
)

# Defined macros for each build config
target_compile_definitions(${ENGINE_TARGET_NAME} PUBLIC
	$<$<CONFIG:Debug>:DEVELOPMENT_BUILD>
	$<$<CONFIG:Release>:SHIPPING_BUILD>
	LOG_FILE_PATH="${CMAKE_BINARY_DIR}/${GAME_TARGET_NAME}/$<CONFIG>/${LOG_FILE_NAME}"
)

target_include_directories(${ENGINE_TARGET_NAME} PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

include(FetchContent)
# moves _deps to the root, so delete ./build doesn't need to clone again
set(FETCHCONTENT_BASE_DIR "${CMAKE_SOURCE_DIR}/_deps")

# only clone deps if ./_deps folder is empty
file(GLOB existing_dep_sources LIST_DIRECTORIES true "${FETCHCONTENT_BASE_DIR}/*-src")
foreach(dep_src_dir IN LISTS existing_dep_sources)
	if(EXISTS "${dep_src_dir}/CMakeLists.txt")
		cmake_path(GET dep_src_dir FILENAME dep_name)
		string(REGEX REPLACE "-src" "" dep_name "${dep_name}")
		string(TOUPPER dep_name "${dep_name}")
		set(FETCHCONTENT_SOURCE_DIR_${dep_name} "${dep_src_dir}")
	endif()
endforeach()


# add sfml lib, version 3.1.0
set(SFML_LIB_NAME SFML)
find_package(${SFML_LIB_NAME} 3.1 COMPONENTS System Window Graphics Audio QUIET)
if(NOT SFML_FOUND)
	set(SFML_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
	set(SFML_BUILD_NETWORK OFF )
	set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
	set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)

	FetchContent_Declare(
		${SFML_LIB_NAME}
		GIT_REPOSITORY 	https://github.com/SFML/SFML
		GIT_TAG 		3.1.0
		GIT_SHALLOW 	TRUE
		)
	FetchContent_MakeAvailable(${SFML_LIB_NAME})
endif()

# add Box2D lib, version 3.2
set(BOX2D_LIB_NAME box2d)
find_package(${BOX2D_LIB_NAME} 3.2 QUIET)
if(NOT box2d_FOUND)
	FetchContent_Declare(
		${BOX2D_LIB_NAME}
		GIT_REPOSITORY 	https://github.com/erincatto/box2d
		GIT_TAG 		v3.2.0
		GIT_SHALLOW 	TRUE
	)
	FetchContent_MakeAvailable(${BOX2D_LIB_NAME})
endif()

# Libraries to include
set(ENGINE_LIBS
	sfml-system
	sfml-window
	sfml-graphics
	sfml-audio
	box2d
)
	
target_link_libraries(${ENGINE_TARGET_NAME} PUBLIC ${ENGINE_LIBS})

function(CopyLibToTarget TARGET_NAME LIB_NAME)
	add_custom_command(TARGET ${TARGET_NAME}
		POST_BUILD
		COMMAND
		${CMAKE_COMMAND} -E copy_if_different
		$<TARGET_FILE:${LIB_NAME}>
		$<TARGET_FILE_DIR:${TARGET_NAME}>
	)
endfunction()

# copy sfml lib files to the engine
foreach(libraryItem ${ENGINE_LIBS})
	CopyLibToTarget(${ENGINE_TARGET_NAME} ${libraryItem})
endforeach()