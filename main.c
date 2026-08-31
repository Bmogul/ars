#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <stdio.h>

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount){

}

int device_enumeration(){
  ma_context context;
  if(ma_context_init(NULL, 0, NULL, &context) != MA_SUCCESS)
    return -1;
  
  ma_device_info* pCaptureInfos;
  ma_uint32 captureCount;
  ma_device_info* pPlaybackInfos;
  ma_uint32 playbackCount;

  if(ma_context_get_devices(&context, &pPlaybackInfos, &playbackCount, &pCaptureInfos, &captureCount) != MA_SUCCESS)
    return -1;

  for(ma_uint32 iDevice = 0; iDevice < playbackCount; iDevice += 1)
    printf("Playback device[%d] - %s\n", iDevice, pPlaybackInfos[iDevice].name);
  for(ma_uint32 iDevice = 0; iDevice < captureCount; iDevice += 1)
    printf("Capture device[%d] - %s\n", iDevice, pCaptureInfos[iDevice].name);

  ma_context_uninit(&context);

  return 0;
}

int main(){
  printf("Hello, world!\n");

  ma_device_config config_input = ma_device_config_init(ma_device_type_capture);
  config_input.capture.format = ma_format_unknown;
  config_input.capture.channels = 0;
  config_input.sampleRate = 0;
  config_input.dataCallback = data_callback;
  // config_input.pUserData = pMyC

  ma_device device; 
  if(ma_device_init(NULL, &config_input, &device) != MA_SUCCESS)
    return -1;

  ma_device_start(&device);

  ma_device_uninit(&device);
  
  return device_enumeration();
}
