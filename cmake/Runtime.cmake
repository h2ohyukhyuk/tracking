# Copy runtime DLLs next to each executable, including OpenCV's video plugin.
function(tracking_runtime target)
  if(WIN32)
    add_custom_command(TARGET ${target} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:${target}> $<TARGET_FILE_DIR:${target}>
      COMMAND_EXPAND_LISTS VERBATIM)
    file(GLOB ffmpeg_plugins "${OpenCV_DIR}/../bin/opencv_videoio_ffmpeg*.dll"
      "${OpenCV_DIR}/x64/vc*/bin/opencv_videoio_ffmpeg*.dll")
    foreach(plugin IN LISTS ffmpeg_plugins)
      add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${plugin}" "$<TARGET_FILE_DIR:${target}>"
        VERBATIM)
    endforeach()
  endif()
endfunction()
