STDOUT.sync = true

def hsv_to_rgb(h, s, v)
  h_i = (h * 6).to_i
  f = h * 6 - h_i
  p = v * (1 - s)
  q = v * (1 - f * s)
  t = v * (1 - (1 - f) * s)

  r, g, b = case h_i % 6
  when 0 then [v, t, p]
  when 1 then [q, v, p]
  when 2 then [p, v, t]
  when 3 then [p, q, v]
  when 4 then [t, p, v]
  when 5 then [v, p, q]
  end

  [(r * 255).to_i, (g * 255).to_i, (b * 255).to_i]
end

def print_led(h, s, v)
  r, g, b = hsv_to_rgb(h, s/100.0, v/100.0)
  print "\e[38;2;#{r};#{g};#{b}m\u2588\e[0m "
end

# pixel color in HSV
leds = [
  [0, 0, 0],
  [0, 0, 0],
  [0, 0, 0]
]

# pixel state
states = [
  0,
  0,
  0
]

# pixel tick counter
ticks = [
  0,
  0,
  0
]

# deltas per pixel per tick
deltas = [
  [0, 0, 0],
  [0, 0, 0],
  [0, 0, 0]
]

# read from plan
rules = [
]

output = true

puts "go..."
leds[0] = [180, 100, 100]
leds[1] = [80, 100, 100]
leds[2] = [20, 100, 100]

loop do
  # fake rules to test something
  if states[1] == 0 and ticks[1] >= 100
    deltas[1][2] = -1
    states[1] = 1; ticks[1] = 0
  end
  if states[1] == 1 and ticks[1] >= 100
    deltas[1][2] = 1
    states[1] = 0; ticks[1] = 0
  end

  # update led HSV
  deltas.each_with_index do |delta, i|
    leds[i][0] += delta[0]
    leds[i][1] += delta[1]
    leds[i][2] += delta[2]
  end

  # update ticks
  ticks.each_with_index do |t, i|
    ticks[i] += 1
  end

  if output
    leds.each do |h,s,v|
      print_led(h, s, v)
    end
    print "\e[0m\r"
  end
  sleep(0.01)
end

# reset terminal
print "\e[0m\n"

