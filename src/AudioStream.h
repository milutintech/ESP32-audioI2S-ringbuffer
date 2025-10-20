/*
 * AudioStream.h
 *
 * Abstract interface for custom audio data sources
 * Allows feeding audio data from RAM buffers, encrypted streams, etc.
 * without writing to filesystem
 */

#ifndef AUDIO_STREAM_H
#define AUDIO_STREAM_H

#include <Arduino.h>

/**
 * Abstract interface for custom audio data sources
 *
 * Implement this interface to provide audio data from sources
 * other than the filesystem (e.g., RAM buffers, encrypted streams,
 * network streams, etc.)
 */
class AudioDataStream {
public:
    virtual ~AudioDataStream() {}

    /**
     * Read data from stream
     * @param buffer Destination buffer
     * @param length Number of bytes to read
     * @return Number of bytes actually read (0 = EOF or error)
     */
    virtual size_t read(uint8_t* buffer, size_t length) = 0;

    /**
     * Get total stream size
     * @return Total size in bytes, or 0 if unknown/unlimited
     */
    virtual size_t size() const = 0;

    /**
     * Seek to position in stream
     * @param position Byte position from start
     * @return true if successful, false if seeking not supported
     */
    virtual bool seek(size_t position) = 0;

    /**
     * Get current read position
     * @return Current position in bytes from start
     */
    virtual size_t position() const = 0;

    /**
     * Check if stream has data available
     * @return true if more data can be read
     */
    virtual bool available() const = 0;

    /**
     * Close/cleanup the stream
     */
    virtual void close() = 0;
};

#endif // AUDIO_STREAM_H
