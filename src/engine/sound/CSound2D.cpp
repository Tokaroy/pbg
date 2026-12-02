#include <dolphin/vi.h>
#include "engine/sound/CSound2D.h"
#include "engine/sound/DkSound.h"
#include "dont_inline_hack.h"

namespace DKSND {

CSound2D::CSound2D(ISample* sample) {
    m_panning = 0.0f;
    DefaultConstructor(sample);

    if (sample == NULL) {
        return;
    }

    if (sample->Is3D()) {
        if (sample->m_unk0 > 0) {
            sample->m_unk0--;
        }
        return;
    }

    CreateSound2DSpecific();
}

CSound2D::CSound2D(std::string* str) {
    m_panning = 0.0f;
    DefaultConstructor(str);

    if (m_sample == NULL) {
        return;
    }

    if (m_sample->Is3D()) {
        if (m_sample->m_unk0 > 0) {
            m_sample->m_unk0--;
        }
        return;
    }

    CreateSound2DSpecific();
}

void CSound2D::Clear() {
    DONT_INLINE_HACK();
    ClearGeneric();
    m_panning = 0.0f;
}

void CSound2D::DestroySound2D() {
    DONT_INLINE_HACK();
    Destroy();
}

void CSound2D::SetPanning(F32 panning) {
    if (panning > 1.0f) {
        m_panning = 1.0f;
    } else if (panning < -1.0f) {
        m_panning = -1.0f;
    } else {
        m_panning = panning;
    }

    UpdateSpecific();
}

F32 CSound2D::GetPanning() {
    return m_panning;
}

void CSound2D::DefaultConstructor(std::string* str) {
    Clear();

    m_sample = DkSoundGetEngine()->GetSampleDictionary()->FindSample(str, 1);
    if (m_sample != NULL) {
        m_sample->m_unk0++;
    }

    if (!CreateSoundSpecific()) {
        if (m_sample != NULL && m_sample->m_unk0 > 0) {
            m_sample->m_unk0--;
        }
        m_sample = NULL;
    }
}

void CSound2D::DefaultConstructor(ISample* sample) {
    ClearGeneric();

    m_sample = (CSample*)sample;
    if (m_sample != NULL) {
        m_sample->m_unk0++;
    }

    if (!CreateSoundSpecific()) {
        if (m_sample != NULL && m_sample->m_unk0 > 0) {
            m_sample->m_unk0--;
        }
        m_sample = NULL;
    }
}

void CSound2D::ClearGeneric() {
    m_volume = 1.0f;
    m_pitch = 1.0f;
    m_sample = NULL;
    m_playing = FALSE;
    m_paused = FALSE;
    m_layer = 0;
    m_unk28 = 0;
    m_update_flags = 0;
    m_loop_mode = FALSE;
    m_unk20 = 0;
    m_virtual_voice = NULL;
}

void CSound2D::Destroy() {
    if (m_sample != NULL && m_sample->m_unk0 > 0) {
        m_sample->m_unk0--;
    }

    ReleaseSpecific();
}

void CSound2D::PlayGeneric(U32 a1, U32 a2) {
    DONT_INLINE_HACK();
    if (!m_playing) {
        m_playing = TRUE;
        m_update_flags |= SOUND2D_UPDATE_FLAG_PLAYING;
    } else if (a1 == 1) {
        Restart();
    }

    if (m_paused && a2 != 0) {
        m_paused = FALSE;
        m_update_flags |= SOUND2D_UPDATE_FLAG_PAUSED;
        if (a2 == 1) {
            Restart();
        }
    }

    UpdateSpecific();

    m_unk20 = 0;
}

void CSound2D::Stop() {
    if (m_playing) {
        m_playing = FALSE;
        m_update_flags |= SOUND2D_UPDATE_FLAG_PLAYING;
    }

    if (m_paused) {
        m_paused = FALSE;
        m_update_flags |= SOUND2D_UPDATE_FLAG_PAUSED;
    }
    UpdateSpecific();
}

void CSound2D::Resume() {
    if (m_paused) {
        m_paused = FALSE;
        m_update_flags |= SOUND2D_UPDATE_FLAG_PAUSED;
        UpdateSpecific();
    }
}

void CSound2D::Pause() {
    if (!m_paused) {
        m_paused = TRUE;
        m_update_flags |= SOUND2D_UPDATE_FLAG_PAUSED;
        UpdateSpecific();
    }
}

void CSound2D::SetLayer(U32 layer) {
    m_layer = layer;
    DkSoundGetEngine()->AddLayer(layer);
}

void CSound2D::SetVolume(F32 volume) {
    m_volume = volume;
    m_update_flags |= SOUND2D_UPDATE_FLAG_VOLUME;
    UpdateSpecific();
}

void CSound2D::SetPitch(F32 pitch) {
    m_pitch = pitch;
    m_update_flags |= SOUND2D_UPDATE_FLAG_PITCH;
    UpdateSpecific();
}

void CSound2D::SetLoopMode(BOOL loop_mode) {
    m_loop_mode = loop_mode;
    m_update_flags |= SOUND2D_UPDATE_FLAG_LOOP_MODE;
    UpdateSpecific();
}

U32 CSound2D::GetLayer() {
    return m_layer;
}

F32 CSound2D::GetVolume() {
    return m_volume;
}

F32 CSound2D::GetPitch() {
    return m_pitch;
}

CSample* CSound2D::GetSample() {
    return m_sample;
}

BOOL CSound2D::GetLoopMode() {
    return m_loop_mode;
}

void CSound2D::Restart() {
    m_unk20 = 1;
    m_update_flags |= SOUND2D_UPDATE_FLAG_RESTART;
}

BOOL CSound2D::IsPlaying() {
    return m_playing;
}

BOOL CSound2D::CreateSoundSpecific() {
    m_finished = FALSE;
    m_stream = NULL;

    CSample* sample = GetSample();
    if (sample == NULL) {
        return FALSE;
    }

    if (!sample->IsStreamed()) {
        m_virtual_voice = NULL;
        m_virtual_voice = DkSoundGetEngine()->RWAGetFreeVirtualVoice();
        if (m_virtual_voice == NULL) {
            return FALSE;
        }
        _rwaVirtualVoiceSetWave(m_virtual_voice, sample->RWAGetOSWave());
        m_virtual_voice->state.Priority = 1.0f;
        m_update_flags = 0;
        m_update_flags = SOUND2D_UPDATE_FLAG_LOOP_MODE | SOUND2D_UPDATE_FLAG_PLAYING | SOUND2D_UPDATE_FLAG_PITCH | SOUND2D_UPDATE_FLAG_VOLUME;
        UpdateSpecific();
    }

    return TRUE;
}

BOOL CSound2D::ReleaseSpecific() {
    CSample* sample = GetSample();
    if (sample != NULL && !sample->IsStreamed()) {
        if (m_virtual_voice != NULL) {
            _rwaVirtualVoiceSetTrigger(m_virtual_voice, FALSE);
            DkSoundGetEngine()->RWAFreeVirtualVoice(m_virtual_voice);
        }
        m_virtual_voice = NULL;
    }

    return TRUE;
}

BOOL CSound2D::GlobalUpdateSpecific() {
    CSample* sample = GetSample();
    if (sample == NULL) {
        return FALSE;
    }

    if (!sample->IsStreamed()) {
        if (m_virtual_voice == NULL) {
            return FALSE;
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_VOLUME) {
            m_virtual_voice->state.Gain = m_volume;
            if (m_virtual_voice->state.RealVoice != NULL) {
                RwaObjHandleSetParamReal(m_virtual_voice->state.RealVoice, 5, 1, m_volume);
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_PITCH) {
            m_virtual_voice->state.Frequency = sample->GetFrequency() * m_pitch;
            if (m_virtual_voice->state.RealVoice != NULL) {
                RwaObjHandleSetParamReal(m_virtual_voice->state.RealVoice, 4, 1, sample->GetFrequency() * m_pitch);
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_PLAYING) {
            if (m_playing && !m_virtual_voice->state.Trigger) {
                m_finished = FALSE;
                _rwaVirtualVoiceSetTrigger(m_virtual_voice, TRUE);
            }
            if (!m_playing && m_virtual_voice->state.Trigger) {
                m_finished = TRUE;
                _rwaVirtualVoiceSetTrigger(m_virtual_voice, FALSE);
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_RESTART) {
            m_finished = FALSE;
            _rwaVirtualVoiceSetTrigger(m_virtual_voice, TRUE);
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_PAUSED) {
            if (!m_paused) {
                m_finished = FALSE;
                m_virtual_voice->state.WavePosition = m_wave_position;
                if (m_virtual_voice->state.RealVoice != NULL) {
                    RwaObjHandleSetParamUInt32(m_virtual_voice->state.RealVoice, 7, 1, m_wave_position);
                }
                _rwaVirtualVoiceSetTrigger(m_virtual_voice, TRUE);
            }
            if (m_paused) {
                U32 position = (m_virtual_voice->state.RealVoice != NULL && m_virtual_voice->state.Trigger) ? RwaObjHandleGetParamUInt32(m_virtual_voice->state.RealVoice, 7, 2, NULL) : m_virtual_voice->state.WavePosition;
                m_virtual_voice->state.WavePosition = position;
                m_wave_position = position;
                _rwaVirtualVoiceSetTrigger(m_virtual_voice, FALSE);
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_LOOP_MODE) {
            if (m_playing) {
                U32 position = (m_virtual_voice->state.RealVoice != NULL && m_virtual_voice->state.Trigger) ? RwaObjHandleGetParamUInt32(m_virtual_voice->state.RealVoice, 7, 2, NULL) : m_virtual_voice->state.WavePosition;
                m_virtual_voice->state.WavePosition = position;
                m_wave_position = position;
                _rwaVirtualVoiceSetTrigger(m_virtual_voice, FALSE);
            }

            m_virtual_voice->state.Loop = m_loop_mode;
            if (m_virtual_voice->state.RealVoice != NULL) {
                RwaObjHandleSetParamInt32(m_virtual_voice->state.RealVoice, 8, 1, m_loop_mode);
            }

            if (m_playing && !m_paused) {
                m_virtual_voice->state.WavePosition = m_wave_position;
                if (m_virtual_voice->state.RealVoice != NULL) {
                    RwaObjHandleSetParamUInt32(m_virtual_voice->state.RealVoice, 7, 1, m_wave_position);
                }
                _rwaVirtualVoiceSetTrigger(m_virtual_voice, TRUE);
            }
        }
    } else {
        if (m_update_flags & SOUND2D_UPDATE_FLAG_VOLUME) {
            RwaStreamGain gain;
            gain.subStream = -1;
            gain.element.gain = m_volume;
            _rwaStreamSetStreamGain(m_stream, &gain);
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_PITCH) {
            if (m_stream != NULL) {
                _rwaStreamSetPitch(m_stream, m_pitch * sample->GetFrequency());
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_PLAYING) {
            if (m_playing) {
                m_finished = FALSE;
                if (m_stream != NULL) {
                    _rwaStreamSetPlayState(m_stream, rwaSTREAMPLAYSTATE_PLAY);
                    DkSoundGetEngine()->BeginUpdate();
                    DkSoundGetEngine()->EndUpdate();

                    // BUG: This condition will never be true, because we just set m_finished to false a few lines above.
                    // CSound3D checks if its emitter is null instead.
                    if (m_finished) {
                        goto check;

                        while (TRUE) {
                            DkSoundGetEngine()->BeginUpdate();
                            DkSoundGetEngine()->EndUpdate();
                            VIWaitForRetrace();

check:
                            RwaStreamStatus status = _rwaStreamGetStatus(m_stream);
                            if (status == rwaSTREAMSTATUS_PLAYING || status == rwaSTREAMSTATUS_NOMEDIA) {
                                break;
                            }
                        }

                        m_position = NULL;
                    }
                }
            }
            if (!m_playing) {
                m_finished = TRUE;
                if (m_stream != NULL) {
                    _rwaStreamSetPlayState(m_stream, rwaSTREAMPLAYSTATE_STOP);

                    RwaStreamPosParams params;
                    RwaStreamPos pos;
                    params.flush = FALSE;
                    params.pos = &pos;
                    pos.segmentType = rwaSTREAMPOSSEGMENTTYPE_INDEX;
                    pos.segment.index = 0;
                    pos.timeType = rwaSTREAMPOSTIMETYPE_SAMPLES;
                    pos.time.samples = 0;
                    _rwaStreamSetStreamPos(m_stream, &params);

                    DkSoundGetEngine()->BeginUpdate();
                    DkSoundGetEngine()->EndUpdate();
                    VIWaitForRetrace();
                }
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_RESTART) {
            if (m_stream != NULL) {
                m_finished = FALSE;
                _rwaStreamSetPlayState(m_stream, rwaSTREAMPLAYSTATE_STOP);
                _rwaStreamSetPlayState(m_stream, rwaSTREAMPLAYSTATE_PLAY);
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_PAUSED) {
            if (!m_paused && m_stream != NULL) {
                _rwaStreamSetPlayState(m_stream, rwaSTREAMPLAYSTATE_PLAY);
            }
            if (m_paused && m_stream != NULL) {
                _rwaStreamSetPlayState(m_stream, rwaSTREAMPLAYSTATE_PAUSE);
            }
        }

        if (m_update_flags & SOUND2D_UPDATE_FLAG_LOOP_MODE) {
            if (m_stream != NULL) {
                _rwaStreamSetLoopSegment(m_stream, m_loop_mode);
            }
        }
    }

    m_update_flags = 0;
    return TRUE;
}

BOOL CSound2D::IsLooping() {
    BOOL looping = FALSE;
    if (m_virtual_voice == NULL) {
        return FALSE;
    }

    if (m_playing && !m_paused && m_loop_mode) {
        U32 position = (m_virtual_voice->state.RealVoice != NULL && m_virtual_voice->state.Trigger) ? RwaObjHandleGetParamUInt32(m_virtual_voice->state.RealVoice, 7, 2, NULL) : m_virtual_voice->state.WavePosition;
        m_virtual_voice->state.WavePosition = position;
        m_wave_position = position;

        looping = (m_wave_position < m_last_wave_position_maybe);
        m_last_wave_position_maybe = m_wave_position;
    }

    return looping;
}

BOOL CSound2D::IsFinished() {
    BOOL finished = FALSE;

    if (m_finished) {
        return TRUE;
    }

    if (m_sample->IsStreamed()) {
        if (m_stream == NULL) {
            return TRUE;
        }

        if (m_playing && !m_paused) {
            RwaStreamStatus status = _rwaStreamGetStatus(m_stream);
            if ((int)m_position != NULL) { // what? (this has to be a signed comparison)
                if (status == rwaSTREAMSTATUS_PLAYING) {
                    m_position = NULL;
                }
                return FALSE;
            }

            finished = (status != rwaSTREAMSTATUS_PLAYING && status != rwaSTREAMSTATUS_OPENING && status != rwaSTREAMSTATUS_STARVED);
        }
    } else {
        if (m_virtual_voice == NULL || !m_playing) {
            finished = TRUE;
        } else if (m_playing && !m_paused && !m_loop_mode) {
            finished = !m_virtual_voice->state.Trigger;
        }
    }

    if (finished) {
        m_playing = FALSE;
        m_finished = TRUE;
    }

    return finished;
}

}
