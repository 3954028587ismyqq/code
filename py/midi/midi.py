from mido import Message, MidiFile, MidiTrack, MetaMessage, bpm2tempo

# 创建文件，每拍 480 ticks
mid = MidiFile(ticks_per_beat=480)
drum_track = MidiTrack()
mid.tracks.append(drum_track)

DRUM_CHANNEL = 9
KICK_NOTE = 36
TICKS_PER_BEAT = 480

# 设置速度：120 BPM
drum_track.append(MetaMessage('set_tempo', tempo=bpm2tempo(480), time=0))

# 四个底鼓，每个持续一拍
for beat in range(1024):
    # 第一个音符立即开始；后续音符紧接上一个 note_off，所以 time=0
    drum_track.append(Message('note_on',
                              channel=DRUM_CHANNEL,
                              note=KICK_NOTE,
                              velocity=(127 if beat % 3 == 0 else 60),
                              time=0))
    # 持续一拍后关闭
    drum_track.append(Message('note_off',
                              channel=DRUM_CHANNEL,
                              note=KICK_NOTE,
                              velocity=0,
                              time=TICKS_PER_BEAT))

mid.save('kick_drum_track.mid')
