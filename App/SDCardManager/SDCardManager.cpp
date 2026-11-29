#include "SDCardManager.hpp"

bool Application::SDCardManager::init() 
{
    FRESULT res;
    res = f_mount(&fs, "", 0);
    
	res = f_mount(&fs, "", 1);
	if (res != FR_OK )
	{
	     return false;
	}
	return true;
}

bool Application::SDCardManager::openFile(const char* filename) 
{
    FRESULT res;
    res = f_open(&file, filename, FA_READ);
    if( FR_OK != res)
    {
        return false;
    }
    return true;
    
}
bool Application::SDCardManager::readImage(uint16_t* imageBuffer, uint32_t bufferSize) 
{
    FRESULT res;
    res = f_read(&file, imageBuffer, bufferSize, &br);
    if (res != FR_OK || br != bufferSize)
    {
        return false;
    }
    return true;
}
bool Application::SDCardManager::readFile(char* fileBuffer, uint32_t bufferSize, uint32_t& bytesRead)
{
    bytesRead = 0;
    const FSIZE_t fileSize = f_size(&file);
    if (fileSize > bufferSize)
    {
        return false;
    }

    const FRESULT res = f_read(&file, fileBuffer, static_cast<UINT>(fileSize), &br);
    if (res != FR_OK)
    {
        return false;
    }

    bytesRead = br;
    return true;
}
bool Application::SDCardManager::seekFile(const char* filename, uint32_t offset) 
{
    FRESULT res;
    res = f_lseek(&file, offset);
    if (res != FR_OK)
    {
        return false;
    }
    return true;
}

bool Application::SDCardManager::closeFile() 
{
    FRESULT res;
    res = f_close(&file);
    if (res != FR_OK)
    {
        return false;
    }
    return true;
}
