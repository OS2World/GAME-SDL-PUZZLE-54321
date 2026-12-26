    #include <assert.h>
    #include <string.h>
    #include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
    #include <SDL3/SDL.h>
    #include "soundDev.h"

    #ifndef M_PI
     #define M_PI 3.14159
    #endif
    NKlein_54321::SoundDev::SoundDev( void )
            : currentBuf( 0 ), currentPtr( 0 ), currentLen( 0 )
    {
            SDL_AudioSpec desired;

            desired.freq = FREQ;
            desired.format = SDL_AUDIO_S16;
            desired.channels = 1;
            this->stream = ::SDL_OpenAudioDeviceStream(
                    SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &desired,
                    SoundDev::callbackTrampoline, this
                );
            this->opened = ( this->stream != 0 );

        if ( this->opened ) {
                this->dingLen = 0;
                double volume = 0.0;
                Uint16* ptr = (Uint16*)&this->dingBuf[ 0 ];

                while ( this->dingLen < FREQ && volume < 8192.0 ) {
                        double angle = ( (double)this->dingLen / (double)FREQ * M_PI * 512.0 );
                        int ival = (int)( ::sin( angle ) * volume );

                            if ( ival >= 32767 ) {
                                ival = 32767;
                            } else if ( ival < -32768 ) {
                                ival = -32768;
                            }

                        unsigned short val = ( ival & 0x00FFFF );
                        *ptr++ = val;
                        this->dingLen += sizeof( Uint16 );
                    volume += 8192.0 * 64.0 / (double)FREQ;
                }

                while ( this->dingLen < FREQ && volume > 1.0 ) {
                        double angle = ( (double)this->dingLen / (double)FREQ * M_PI * 512.0 );
                        int ival = (int)( ::sin( angle ) * volume );

                            if ( ival >= 32767 ) {
                                ival = 32767;
                            } else if ( ival < -32768 ) {
                                ival = -32768;
                            }

                        unsigned short val = ( ival & 0x00FFFF );
                        *ptr++ = val;
                        this->dingLen += sizeof( Uint16 );
                    volume *= 0.90;
                }
        }
    }
        NKlein_54321::SoundDev::~SoundDev( void )
        {
            if ( this->opened ) {
                ::SDL_DestroyAudioStream( this->stream );
            }

            delete[] this->currentBuf;
        }
        void
        NKlein_54321::SoundDev::play( Uint8* buffer, unsigned int len )
        {
            ::SDL_LockAudioStream( this->stream );

            delete[] this->currentBuf;

            this->currentBuf = new Uint8[ len ];
            ::memcpy( this->currentBuf, buffer, len );

            this->currentPtr = this->currentBuf;
            this->currentLen = len;

            ::SDL_UnlockAudioStream( this->stream );
            ::SDL_ResumeAudioStreamDevice( this->stream );
        }
        void
        NKlein_54321::SoundDev::ding( void )
        {
            this->play( this->dingBuf, this->dingLen );
        }
        void
        NKlein_54321::SoundDev::callback( Uint8* stream, int len )
        {
            if ( this->currentLen > 0 ) {
                unsigned int copyLen = this->currentLen;

                if ( copyLen > (unsigned int)len ) {
                    copyLen = len;
                }

                ::memcpy( stream, this->currentPtr, copyLen );
                this->currentPtr += copyLen;
                this->currentLen -= copyLen;

                stream += copyLen;
                len -= copyLen;
            }

            if ( len > 0 ) {
                ::memset( stream, 0, len );
            }
        }
        void SDLCALL
        NKlein_54321::SoundDev::callbackTrampoline(
                void* userData, SDL_AudioStream* stream, int additional, int total
            )
        {
            assert( userData != 0 );
            SoundDev* dev = (SoundDev*)userData;
            Uint8 chunk[ 1024 ];

            while ( additional > 0 ) {
                int len = additional > (int)sizeof( chunk ) ? (int)sizeof( chunk ) : additional;
                dev->callback( chunk, len );
                ::SDL_PutAudioStreamData( stream, chunk, len );
                additional -= len;
            }
        }
