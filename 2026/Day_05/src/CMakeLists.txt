add_executable(${DAY})

target_sources(${DAY}
	PRIVATE
		main.cpp
)

target_link_libraries(${DAY}
	PRIVATE
		${DAY}_lib
)
