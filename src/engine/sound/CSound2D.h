#ifndef ENGINE_SOUND_CSOUND2D_H
#define ENGINE_SOUND_CSOUND2D_H

#include <rwa/rwastream.h>
#include <rwa/objects/rwavirtualvoiceobj.h>
#include "engine/sound/ISound2D.h"
#include "engine/wrap/DKW_V3d.h"

#define SOUND2D_UPDATE_FLAG_VOLUME    (1 << 0)
#define SOUND2D_UPDATE_FLAG_PITCH     (1 << 1)
#define SOUND2D_UPDATE_FLAG_PLAYING   (1 << 2)
#define SOUND2D_UPDATE_FLAG_RESTART   (1 << 3)
#define SOUND2D_UPDATE_FLAG_PAUSED    (1 << 4)
#define SOUND2D_UPDATE_FLAG_UNK5      (1 << 5)
#define SOUND2D_UPDATE_FLAG_LOOP_MODE (1 << 6)

namespace DKSND {

class CSound2D : public ISound2D {
public:
    F32 m_panning;
    U8 m_update_flags;
    F32 m_volume;
    U32 m_layer;
    F32 m_pitch;
    CSample* m_sample;
    BOOL m_playing;
    U32 m_unk20;
    BOOL m_paused;
    U32 m_unk28;
    BOOL m_loop_mode;
    RwaVirtualVoice* m_virtual_voice;
    RwaStream* m_stream;
    U32 m_wave_position;
    U32 m_last_wave_position_maybe;
    BOOL m_finished;

    // This one is weird. CSound2Ds are created using CSoundEngine::CreateSound2D. From there,
    // 0x44 bytes are allocated off the heap for a CSound2D.
    // Some parts of CSound2D code will access this member. This member is located at offset 0x44.
    // See the problem here?
    //
    // I'm not sure what to do about this yet...
    CDKW_V3d* m_position;

public:
    CSound2D(ISample* sample);
    CSound2D(std::string*);
    virtual ~CSound2D() {
        DestroySound2D();
    }

    virtual void SetVolume(F32 volume);
    virtual F32 GetVolume();
    virtual void SetPitch(F32 pitch);
    virtual F32 GetPitch();
    virtual CSample* GetSample();
    virtual void SetLayer(U32 layer);
    virtual U32 GetLayer();
    virtual void Play(U32 a1, U32 a2) { PlayGeneric(a1, a2); }
    virtual void Stop();
    virtual void Pause();
    virtual void Resume();
    virtual void SetLoopMode(BOOL loop_mode);
    virtual BOOL GetLoopMode();
    virtual BOOL IsLooping();
    virtual BOOL IsFinished();
    virtual BOOL IsPlaying();
    virtual U32 GetType() { return 0; }
    virtual void SetPanning(F32);
    virtual F32 GetPanning();

    void DefaultConstructor(std::string*);
    void DefaultConstructor(ISample* sample);

    void Clear();
    void DestroySound2D();
    void ClearGeneric();
    void Destroy();
    void UpdateSpecific();
    void Restart();
    void PlayGeneric(U32, U32);

    BOOL CreateSoundSpecific();
    BOOL ReleaseSpecific();
    BOOL GlobalUpdateSpecific();
    void CreateSound2DSpecific();
};
// FIXME: 0x44
REQUIRE_SIZE(CSound2D, 0x48);

}

#endif
