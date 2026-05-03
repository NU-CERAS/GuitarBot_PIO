# python file to play midi files from raspberry pi using mido
import mido
import time

# find midi port on teensy

port = mido.open_output('Teensy MIDI 1')
# load midi file & play
mid = mido.MidiFile('python/logic_test_code.mid')
for msg in mid.play():
    port.send(msg)