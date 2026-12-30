#include <juce_audio_utils/juce_audio_utils.h>
using namespace juce;

const char* IDS[] = {"wave1","wave2","mix","semi","detune","fm","drop","sweep","attack","decay","sustain","release","cutoff","reso","env","dirt","width","space","tone","level"};
struct Info { const char *label, *tip; float lo, hi, def, skew; };
const Info INFO[] = {
 {"Wave 1","The main shape of the sound",0,4,2,1},{"Wave 2","A second layer",0,4,0,1},
 {"Blend","How much of the second layer you hear",0,1,0,1},{"Layer pitch","How high the second layer is",-24,36,0,1},
 {"Detune","Makes the sound thicker and wobblier",0,50,8,1},{"Metal","Adds a bell-like, metallic edge",0,1,0,1},
 {"Pitch bend","Where the pitch starts before settling",-3,3,0,1},{"Bend time","How long the pitch takes to settle",.01f,3,.1f,.4f},
 {"Attack","How quickly the sound fades in",.001f,3,.01f,.3f},{"Decay","How quickly it drops after the hit",.01f,5,.5f,.4f},
 {"Sustain","How loud it stays while you hold a key",0,1,.7f,1},{"Release","How long it rings after you let go",.01f,5,.3f,.4f},
 {"Filter","Lower is darker, higher is brighter",60,18000,6000,.3f},{"Sharpness","Adds a whistle around the filter",0,.95f,.1f,1},
 {"Filter hit","Extra brightness at the start of a note",0,1,0,1},{"Dirt","Adds grit and distortion",0,1,.1f,1},
 {"Width","How wide it sounds in stereo",0,1,.4f,1},{"Space","Adds room echo (reverb)",0,1,.2f,1},
 {"Tone","Left is dark, right is bright",0,1,.5f,1},{"Level","Automatic volume matching",.02f,4,1,1}};

struct Preset { const char *name; int cat; float v[18]; };
const char* CATS[] = {"808s","Leads","Bells","Plucks","Pads","Keys","FX"};
// wave1,wave2,mix,semi,detune,fm,drop,sweep,attack,decay,sustain,release,cutoff,reso,env,dirt,width,space
const Preset PRESETS[] = {
{"Clean Sub",0,{0,0,0,0,0,0,1,.05f,.002f,3,0,.2f,2000,0,0,.05f,0,0}},
{"Blown Speaker",0,{0,3,.2f,0,0,0,1.5f,.08f,.001f,2.5f,.3f,.15f,3500,.1f,0,.85f,0,0}},
{"Long Slide",0,{0,1,.3f,12,0,0,-1,.4f,.005f,5,.4f,.6f,900,0,0,.3f,0,0}},
{"Punch Knock",0,{0,0,0,0,0,.1f,3,.06f,.001f,.7f,0,.08f,5000,0,0,.4f,0,0}},
{"Buzz 808",0,{2,0,.6f,0,4,0,.8f,.05f,.001f,2,.2f,.2f,500,.3f,.5f,.6f,.1f,0}},
{"Square Rumble",0,{3,0,.5f,-12,0,0,.5f,.1f,.004f,3,.5f,.3f,300,.2f,0,.5f,0,0}},
{"Rage Sub",0,{0,2,.35f,12,12,.2f,2,.03f,.001f,1.8f,.5f,.1f,1800,.2f,.3f,1,.15f,0}},
{"Jerk Saw",1,{2,3,.4f,12,18,0,0,.1f,.003f,.4f,.7f,.15f,7000,.2f,.2f,.35f,.8f,.2f}},
{"Toy Square",1,{3,3,.5f,12,3,0,0,.1f,.002f,.2f,.6f,.08f,9000,0,0,.1f,.2f,.15f}},
{"Cloud Whistle",1,{0,1,.2f,24,9,0,-.2f,.15f,.05f,1,.8f,.5f,12000,0,0,0,.6f,.6f}},
{"Rage Stack",1,{2,2,.5f,7,35,0,0,.1f,.005f,1,.8f,.25f,9000,.1f,0,.7f,1,.25f}},
{"Glitch Lead",1,{3,0,.4f,19,6,.7f,1,.04f,.001f,.3f,.5f,.1f,6000,.4f,.4f,.5f,.5f,.2f}},
{"Soft Flute",1,{1,4,.04f,0,4,0,-.1f,.1f,.08f,.5f,.9f,.3f,3500,0,0,0,.3f,.4f}},
{"Nasal Synth",1,{3,2,.5f,0,14,0,0,.1f,.01f,.6f,.6f,.2f,1500,.85f,.3f,.25f,.4f,.2f}},
{"Ice Bell",2,{0,0,.35f,31,3,.25f,0,.1f,.001f,1.8f,0,1.5f,16000,0,0,0,.5f,.5f}},
{"Music Box",2,{0,1,.3f,24,2,0,0,.1f,.001f,.8f,0,.8f,12000,0,0,0,.3f,.3f}},
{"Dark Chime",2,{0,0,.4f,19,8,.5f,0,.1f,.002f,3,0,2,2500,.1f,0,.1f,.6f,.6f}},
{"Trap Church",2,{0,0,.3f,28,5,.8f,0,.1f,.001f,4,0,3,7000,0,0,.15f,.7f,.7f}},
{"Glass Ping",2,{0,0,.2f,36,0,.15f,0,.1f,.001f,.35f,0,.4f,18000,0,0,0,.9f,.45f}},
{"Broken Bell",2,{0,3,.25f,18,22,.9f,.1f,.5f,.001f,1.5f,0,1,5000,.3f,0,.45f,.8f,.4f}},
{"Short Pluck",3,{2,3,.3f,0,7,0,0,.1f,.001f,.18f,0,.12f,600,.2f,.9f,.1f,.4f,.2f}},
{"Bubble Pluck",3,{0,1,.3f,12,0,0,-1,.04f,.001f,.25f,0,.2f,3000,.6f,.5f,0,.5f,.35f}},
{"Nylon Pick",3,{1,2,.25f,12,3,0,0,.1f,.002f,.9f,0,.3f,1200,0,.6f,.05f,.3f,.25f}},
{"Pixel Pluck",3,{3,3,.5f,24,0,0,0,.1f,.001f,.12f,0,.05f,14000,0,0,.3f,.1f,.1f}},
{"Echo Harp",3,{1,0,.4f,19,10,0,0,.1f,.001f,1.4f,0,1.4f,5000,.1f,.3f,0,.9f,.75f}},
{"Dirty Pizz",3,{2,4,.12f,0,15,0,.3f,.02f,.001f,.2f,0,.1f,900,.5f,.7f,.75f,.6f,.15f}},
{"Haze Pad",4,{2,2,.5f,12,24,0,0,.1f,.8f,2,.8f,2,1400,.1f,0,.1f,1,.6f}},
{"Angel Air",4,{1,4,.15f,0,12,0,0,.1f,1.2f,2,.9f,3,6000,0,0,0,1,.8f}},
{"Night Drone",4,{3,2,.5f,-12,16,.1f,0,.1f,.6f,3,.9f,2.5f,450,.5f,0,.3f,.8f,.5f}},
{"Warm Choir",4,{2,1,.6f,7,19,0,-.05f,.5f,.5f,1,.8f,1.5f,900,.6f,0,0,.9f,.55f}},
{"Frozen Strings",4,{2,3,.3f,24,30,0,0,.1f,.35f,2,.7f,1.8f,4500,0,.2f,.15f,1,.45f}},
{"Lo-fi Piano",5,{1,0,.4f,12,11,.2f,0,.1f,.003f,1.6f,.1f,.4f,2200,0,.3f,.3f,.4f,.25f}},
{"Plugg Keys",5,{0,0,.4f,12,9,.35f,0,.1f,.004f,1.2f,.4f,.5f,8000,0,0,.05f,.7f,.4f}},
{"Cheap Organ",5,{0,3,.3f,19,5,0,0,.1f,.008f,.2f,1,.08f,5000,0,0,.2f,.3f,.15f}},
{"Dream EP",5,{0,1,.3f,0,14,.45f,0,.1f,.01f,2.5f,.3f,1,3000,0,.2f,0,.8f,.55f}},
{"Crushed Keys",5,{3,1,.5f,12,20,.3f,.05f,.2f,.002f,.8f,.3f,.25f,2600,.3f,.4f,.8f,.5f,.2f}},
{"Riser",6,{2,4,.4f,0,30,0,-3,3,.5f,1,1,.5f,8000,.5f,0,.2f,1,.5f}},
{"Laser Zap",6,{3,0,.2f,7,0,.3f,3,.3f,.001f,.4f,0,.2f,12000,.3f,0,.2f,.5f,.3f}},
{"Vinyl Wash",6,{4,4,0,0,0,0,0,.1f,.6f,2,.7f,1.5f,2500,.7f,0,0,1,.5f}},
{"Downer",6,{2,0,.5f,-12,25,.4f,2,3,.01f,3,.5f,1,1800,.4f,.3f,.5f,.8f,.6f}}};

const char* SCALES[] = {"101101011010","101011010101","101101011001","110101011010"};
struct Patch { float v[20]; };

struct Voice {
  ADSR adsr; Patch p{}; int src = -1, n = 0; double sr = 44100, t = 0, a = 0, b = .3, c = 0; float vel = 1, ic[2][2]{}, g = 0; Random rnd; uint32 age = 0;
  void start(const Patch& pt, int note, int from, float velocity, double rate) {
    p = pt; n = note; src = from; vel = velocity; sr = rate; t = a = c = 0; b = .3; zeromem(ic, sizeof(ic));
    adsr.setSampleRate(sr); adsr.setParameters({p.v[8], p.v[9], p.v[10], p.v[11]}); adsr.reset(); adsr.noteOn();
  }
  static float blep(double x, double d) { if (x < d) { x /= d; return float(x+x-x*x-1); } if (x > 1-d) { x = (x-1)/d; return float(x*x+x+x+1); } return 0; }
  float osc(int w, double x, double d) {
    x -= std::floor(x);
    if (w == 0) return (float) std::sin(x * MathConstants<double>::twoPi);
    if (w == 1) return float(4 * std::abs(x - .5) - 1);
    if (w == 2) return float(2 * x - 1) - blep(x, d);
    if (w == 3) return (x < .5 ? 1.f : -1.f) + blep(x, d) - blep(std::fmod(x + .5, 1.0), d);
    return rnd.nextFloat() * 2 - 1;
  }
  void add(float& L, float& R) {
    if (!adsr.isActive()) return;
    float e = adsr.getNextSample();
    double f = MidiMessage::getMidiNoteInHertz(n) * std::pow(2.0, p.v[6] * std::exp(-t * 4 / p.v[7]));
    double d = jmin(.45, f / sr), det = std::pow(2.0, p.v[4] / 1200.0), d2 = d * std::pow(2.0, p.v[3] / 12.0);
    float o2 = osc((int) p.v[1], c, jmin(.45, d2));
    double fm = p.v[5] * .5 * std::sin(c * MathConstants<double>::twoPi);
    float x[2] = { osc((int) p.v[0], a + fm, d), osc((int) p.v[0], b + fm, d) };
    a += d / det; b += d * det; c += d2; a -= std::floor(a); b -= std::floor(b); c -= std::floor(c);
    if ((int(t * sr) & 15) == 0) {
      double hz = jlimit(30.0, sr * .45, p.v[12] * std::pow(2.0, p.v[14] * e * 4 + (p.v[18] - .5) * 4));
      g = (float) std::tan(MathConstants<double>::pi * hz / sr);
    }
    t += 1 / sr;
    float mid = (x[0] + x[1]) * .5f, k = 2 - 1.9f * p.v[13], a1 = 1 / (1 + g * (g + k)), drive = 1 + p.v[15] * 12;
    for (int ch = 0; ch < 2; ++ch) {
      float in = (mid + p.v[16] * (x[ch] - mid)) * (1 - p.v[2]) + o2 * p.v[2];
      float v3 = in - ic[ch][1], v1 = a1 * ic[ch][0] + g * a1 * v3, v2 = ic[ch][1] + g * v1;
      ic[ch][0] = 2 * v1 - ic[ch][0]; ic[ch][1] = 2 * v2 - ic[ch][1];
      (ch ? R : L) += std::tanh(v2 * drive) / std::tanh(drive) * e * e * vel;
    }
  }
};

struct Synth : AudioProcessor {
  AudioProcessorValueTreeState state; MidiKeyboardState keys;
  Voice voices[16]; Reverb verb; uint32 clock = 0; float lim = 0; double sr = 44100, pos = 0; int lastStep = -1, gate = 0;
  std::atomic<int> current{0}, mel[32]; std::atomic<bool> playing{false};

  static AudioProcessorValueTreeState::ParameterLayout layout() {
    AudioProcessorValueTreeState::ParameterLayout l;
    for (int i = 0; i < 20; ++i) { auto& s = INFO[i];
      if (i < 2) l.add(std::make_unique<AudioParameterChoice>(ParameterID{IDS[i],1}, s.label, StringArray{"Smooth","Soft","Buzzy","Hollow","Noise"}, (int) s.def));
      else l.add(std::make_unique<AudioParameterFloat>(ParameterID{IDS[i],1}, s.label, NormalisableRange<float>(s.lo, s.hi, 0, s.skew), s.def)); }
    l.add(std::make_unique<AudioParameterChoice>(ParameterID{"key",1}, "Key", StringArray{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"}, 0));
    l.add(std::make_unique<AudioParameterChoice>(ParameterID{"scale",1}, "Scale", StringArray{"Minor","Major","Harmonic minor","Phrygian"}, 0));
    l.add(std::make_unique<AudioParameterBool>(ParameterID{"lock",1}, "Key lock", true));
    l.add(std::make_unique<AudioParameterBool>(ParameterID{"chord",1}, "One-finger chords", false));
    return l;
  }
  Synth() : AudioProcessor(BusesProperties().withOutput("Out", AudioChannelSet::stereo(), true)), state(*this, nullptr, "S", layout()) {
    for (auto& m : mel) m = 0; load(0);
  }
  float get(const String& id) { return state.getRawParameterValue(id)->load(); }
  void set(const String& id, float v) { auto* p = state.getParameter(id); p->setValueNotifyingHost(p->convertTo0to1(v)); }
  Patch patch() { Patch p; for (int i = 0; i < 20; ++i) p.v[i] = get(IDS[i]); return p; }
  void load(int i) { current = i; for (int k = 0; k < 18; ++k) set(IDS[k], PRESETS[i].v[k]); set("tone", .5f); match(); }
  void match() {  // render a test note and set the level so presets are equally loud
    Voice v; auto p = patch(); p.v[8] = .005f; v.start(p, PRESETS[current].cat == 0 ? 36 : 60, 0, 1, 44100);
    double sum = 0; for (int i = 0; i < 17640; ++i) { float l = 0, r = 0; v.add(l, r); sum += (l*l + r*r) * .5; }
    set("level", jlimit(.05f, 4.f, float(.18 / (std::sqrt(sum / 17640) + 1e-4))));
  }
  bool inScale(int n) { return SCALES[(int) get("scale")][(n - (int) get("key") + 120) % 12] == '1'; }
  int snap(int n) { for (int d = 0; d < 6; ++d) { if (inScale(n - d)) return n - d; if (inScale(n + d)) return n + d; } return n; }
  int up(int n, int steps) { while (steps > 0) if (inScale(++n)) --steps; return n; }

  void on(int note, float vel, bool preview) {
    int src = preview ? 1000 : note; bool bass = PRESETS[current].cat == 0, chord = !preview && !bass && get("chord") > .5f;
    int root = (get("lock") > .5f || chord) ? snap(note) : note;
    int notes[3] = { root, up(root, 2), up(root, 4) }; auto p = patch();
    if (bass) for (auto& v : voices) v.adsr.reset();
    for (int i = 0; i < (chord ? 3 : 1); ++i) {
      Voice* pick = &voices[0];
      for (auto& v : voices) { if (!v.adsr.isActive()) { pick = &v; break; } if (v.age < pick->age) pick = &v; }
      pick->start(p, notes[i], src, vel * (chord ? .6f : 1), sr); pick->age = ++clock;
    }
  }
  void off(int src) { for (auto& v : voices) if (v.src == src) v.adsr.noteOff(); }

  void prepareToPlay(double rate, int) override { sr = rate; verb.setSampleRate(rate); verb.reset(); for (auto& v : voices) v.adsr.reset(); }
  void releaseResources() override {}
  void processBlock(AudioBuffer<float>& buf, MidiBuffer& midi) override {
    ScopedNoDenormals nd; buf.clear(); int N = buf.getNumSamples(); keys.processNextMidiBuffer(midi, 0, N, true);
    double bpm = 140;
    if (auto* h = getPlayHead()) if (auto i = h->getPosition()) if (auto b = i->getBpm()) bpm = *b;
    auto p = patch(); for (auto& v : voices) if (v.adsr.isActive()) v.p = p;
    auto* L = buf.getWritePointer(0); auto* R = buf.getWritePointer(1); auto it = midi.begin();
    for (int s = 0; s < N; ++s) {
      for (; it != midi.end() && (*it).samplePosition <= s; ++it) { auto m = (*it).getMessage();
        if (m.isNoteOn()) on(m.getNoteNumber(), m.getFloatVelocity(), false);
        else if (m.isNoteOff()) off(m.getNoteNumber());
        else if (m.isAllNotesOff() || m.isAllSoundOff()) for (auto& v : voices) v.adsr.reset(); }
      if (playing) {
        int step = int(pos) % 32; pos += bpm * 2 / 60 / sr;
        if (step != lastStep) { lastStep = step; if (--gate == 0) off(1000); int n = mel[step]; if (n > 0) { off(1000); on(n, .8f, true); gate = 2; } }
      } else if (lastStep >= 0) { off(1000); lastStep = -1; pos = 0; }
      for (auto& v : voices) v.add(L[s], R[s]);
      L[s] *= p.v[19]; R[s] *= p.v[19];
    }
    Reverb::Parameters rp; rp.roomSize = .7f; rp.wetLevel = p.v[17] * .3f; rp.dryLevel = .5f - p.v[17] * .1f; rp.width = p.v[16];
    verb.setParameters(rp); verb.processStereo(L, R, N);
    float fall = (float) std::exp(-1.0 / (.2 * sr));
    for (int s = 0; s < N; ++s) {  // limiter: never above -3 dB
      lim = jmax(std::abs(L[s]), std::abs(R[s]), lim * fall);
      if (lim > .7f) { L[s] *= .7f / lim; R[s] *= .7f / lim; }
    }
  }
  void makeMelody() {
    Random r; int base = snap(60 + (int) get("key")), deg = 0, motif[16] = {};
    for (int i = 0; i < 16; i += 2) if (i == 0 || r.nextFloat() < .45f) {
      deg = jlimit(0, 7, deg + r.nextInt(5) - 2); motif[i + (i && r.nextFloat() < .25f ? 1 : 0)] = up(base, deg); }
    for (int i = 0; i < 32; ++i) mel[i] = motif[i % 16];
    for (int i = 24; i < 32; ++i) mel[i] = 0; mel[24] = up(base, r.nextBool() ? 2 : 4); mel[28] = base;
  }
  File midiFile() {
    MidiMessageSequence q;
    for (int i = 0; i < 32; ++i) if (int n = mel[i]) { int end = i + 1; while (end < i + 2 && end < 32 && mel[end] == 0) ++end;
      q.addEvent(MidiMessage::noteOn(1, n, .8f), i * 480); q.addEvent(MidiMessage::noteOff(1, n), end * 480); }
    q.updateMatchedPairs(); MidiFile m; m.setTicksPerQuarterNote(960); m.addTrack(q);
    auto f = File::getSpecialLocation(File::tempDirectory).getChildFile("Sparse melody.mid"); f.deleteFile();
    if (auto o = f.createOutputStream()) m.writeTo(*o);
    return f;
  }
  void getStateInformation(MemoryBlock& d) override {
    auto s = state.copyState(); s.setProperty("preset", current.load(), nullptr);
    StringArray a; for (auto& m : mel) a.add(String(m.load())); s.setProperty("mel", a.joinIntoString(","), nullptr);
    MemoryOutputStream o(d, false); s.writeToStream(o);
  }
  void setStateInformation(const void* d, int n) override {
    auto s = ValueTree::readFromData(d, (size_t) n); if (!s.isValid()) return;
    current = jlimit(0, 39, (int) s["preset"]); auto a = StringArray::fromTokens(s["mel"].toString(), ",", "");
    for (int i = 0; i < 32; ++i) mel[i] = a[i].getIntValue();
    state.replaceState(s);
  }
  AudioProcessorEditor* createEditor() override; bool hasEditor() const override { return true; }
  const String getName() const override { return "Sparse"; }
  bool acceptsMidi() const override { return true; } bool producesMidi() const override { return false; }
  double getTailLengthSeconds() const override { return 5; }
  int getNumPrograms() override { return 1; } int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {} const String getProgramName(int) override { return {}; }
  void changeProgramName(int, const String&) override {}
};

struct DragPad : TextButton {
  Synth& s; DragPad(Synth& x) : TextButton("Drag MIDI to FL"), s(x) {}
  void mouseDrag(const MouseEvent&) override {
    bool any = false; for (auto& m : s.mel) any = any || m > 0;
    if (any && !DragAndDropContainer::findParentDragContainerFor(this)->isDragAndDropActive())
      DragAndDropContainer::performExternalDragDropOfFiles({s.midiFile().getFullPathName()}, false, this);
  }
};

struct Editor : AudioProcessorEditor, ListBoxModel, DragAndDropContainer {
  Synth& s; TooltipWindow tips{this, 400}; ApplicationProperties props;
  TextEditor search; ComboBox cat, key, scale; ListBox list{"", this}; Array<int> shown; std::vector<ValueTree> undo;
  TextButton simple{"Simple"}, adv{"Advanced"}, prev{"< Previous"}, next{"Next >"}, fav{"Favourite on/off"}, gen{"Generate melody"}, play{"Preview / Stop"}, surprise{"Surprise me"}, back{"Undo"};
  ToggleButton lock{"Key lock"}, chord{"One-finger chords"}; DragPad drag; MidiKeyboardComponent piano;
  Slider knob[19]; Label name[19];
  std::vector<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>> sa; std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment> ka, ca, w1, w2; std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> la, ha;
  ComboBox wave[2]; bool advanced = false;

  Editor(Synth& x) : AudioProcessorEditor(x), s(x), drag(x), piano(x.keys, MidiKeyboardComponent::horizontalKeyboard) {
    PropertiesFile::Options o; o.applicationName = "Sparse"; o.filenameSuffix = ".settings"; o.osxLibrarySubFolder = "Application Support"; props.setStorageParameters(o);
    for (Component* c : std::initializer_list<Component*>{&search,&cat,&key,&scale,&list,&simple,&adv,&prev,&next,&fav,&gen,&play,&surprise,&back,&lock,&chord,&drag,&piano}) addAndMakeVisible(c);
    search.setTextToShowWhenEmpty("Search sounds...", Colours::grey); search.onTextChange = [this] { filter(); };
    cat.addItem("All", 1); cat.addItem("Favourites", 2); for (int i = 0; i < 7; ++i) cat.addItem(CATS[i], i + 3);
    cat.setSelectedId(1, dontSendNotification); cat.onChange = [this] { filter(); };
    for (int i = 2; i < 19; ++i) { auto& k = knob[i]; k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag); k.setTextBoxStyle(Slider::NoTextBox, false, 0, 0); k.setPopupDisplayEnabled(true, false, this);
      k.setTooltip(String(INFO[i].label) + ": " + INFO[i].tip); addChildComponent(k);
      name[i].setText(INFO[i].label, dontSendNotification); name[i].setJustificationType(Justification::centred); addChildComponent(name[i]);
      sa.push_back(std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(s.state, IDS[i], k));
      k.onDragEnd = [this] { s.match(); }; }
    auto combo = [this](ComboBox& c, const char* id, const char* tip) { c.addItemList(s.state.getParameter(id)->getAllValueStrings(), 1); c.setTooltip(tip);
      return std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment>(s.state, id, c); };
    ka = combo(key, "key", "Key: the home note of your beat"); ca = combo(scale, "scale", "Scale: the mood. Minor is a good start for trap");
    for (int i = 0; i < 2; ++i) addChildComponent(wave[i]);
    w1 = combo(wave[0], "wave1", INFO[0].tip); w2 = combo(wave[1], "wave2", INFO[1].tip);
    la = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(s.state, "lock", lock); ha = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(s.state, "chord", chord);
    lock.setTooltip("Key lock: every key you press stays in key"); chord.setTooltip("One key plays a whole chord (off for 808s)");
    gen.setTooltip("Makes a simple 4-bar loop in your key"); play.setTooltip("Hear the loop with the current sound"); drag.setTooltip("Drag onto the FL Studio Piano roll or Playlist");
    surprise.setTooltip("A small random change to this sound"); back.setTooltip("Undo the last surprise");
    simple.onClick = [this] { advanced = false; resized(); }; adv.onClick = [this] { advanced = true; resized(); };
    prev.onClick = [this] { step(-1); }; next.onClick = [this] { step(1); };
    fav.onClick = [this] { auto id = "fav" + String(s.current.load()); auto* f = props.getUserSettings(); f->setValue(id, !f->getBoolValue(id)); f->saveIfNeeded(); filter(); };
    gen.onClick = [this] { s.makeMelody(); }; play.onClick = [this] { s.playing = !s.playing; };
    surprise.onClick = [this] { undo.push_back(s.state.copyState()); Random r;
      auto nudge = [&](const char* id, float amt) { auto* p = s.state.getParameter(id); p->setValueNotifyingHost(jlimit(0.f, 1.f, p->getValue() + (r.nextFloat() * 2 - 1) * amt)); };
      for (auto id : {"cutoff","decay","release","mix","detune","width","space"}) nudge(id, .12f);
      for (auto id : {"fm","dirt","reso"}) nudge(id, .07f);
      s.match(); };
    back.onClick = [this] { if (!undo.empty()) { s.state.replaceState(undo.back()); undo.pop_back(); } };
    setSize(760, 520); filter();
  }
  ~Editor() override { s.playing = false; }
  void filter() {
    shown.clear(); int c = cat.getSelectedId();
    for (int i = 0; i < 40; ++i) if ((c == 1 || (c == 2 && props.getUserSettings()->getBoolValue("fav" + String(i))) || PRESETS[i].cat == c - 3)
        && String(PRESETS[i].name).containsIgnoreCase(search.getText())) shown.add(i);
    list.updateContent(); list.deselectAllRows(); list.selectRow(shown.indexOf(s.current.load())); list.repaint();
  }
  void choose(int i) { if (i != s.current) { undo.clear(); s.load(i); } }
  void step(int d) { if (shown.isEmpty()) return; int n = shown.size(), at = shown.indexOf(s.current.load());
    int to = at < 0 ? 0 : (at + d + n) % n; choose(shown[to]); list.selectRow(to); }
  int getNumRows() override { return shown.size(); }
  void selectedRowsChanged(int r) override { if (isPositiveAndBelow(r, shown.size())) choose(shown[r]); }
  void paintListBoxItem(int r, Graphics& g, int w, int h, bool sel) override {
    if (!isPositiveAndBelow(r, shown.size())) return; int i = shown[r];
    if (sel) g.fillAll(Colour(0xff6d4aff)); g.setColour(Colours::white);
    g.drawText(String(props.getUserSettings()->getBoolValue("fav" + String(i)) ? "* " : "  ") + PRESETS[i].name, 6, 0, w - 70, h, Justification::centredLeft);
    g.setColour(Colours::grey); g.drawText(CATS[PRESETS[i].cat], w - 64, 0, 60, h, Justification::centredRight);
  }
  void paint(Graphics& g) override { g.fillAll(Colour(0xff15131c)); }
  void resized() override {
    auto a = getLocalBounds().reduced(10); piano.setBounds(a.removeFromBottom(70));
    auto row = [&](std::initializer_list<Component*> cs) { auto r = a.removeFromBottom(34); int w = r.getWidth() / (int) cs.size(); for (auto* c : cs) c->setBounds(r.removeFromLeft(w).reduced(3)); };
    row({&gen, &play, &drag, &surprise, &back}); row({&key, &scale, &lock, &chord});
    auto top = a.removeFromTop(30); simple.setBounds(top.removeFromLeft(100)); adv.setBounds(top.removeFromLeft(100));
    auto left = a.removeFromLeft(270); search.setBounds(left.removeFromTop(28)); cat.setBounds(left.removeFromTop(28));
    auto nav = left.removeFromBottom(30); prev.setBounds(nav.removeFromLeft(80)); next.setBounds(nav.removeFromRight(80)); fav.setBounds(nav); list.setBounds(left);
    a.removeFromLeft(10); for (auto& w : wave) w.setVisible(advanced);
    if (advanced) { auto r = a.removeFromTop(28); wave[0].setBounds(r.removeFromLeft(r.getWidth() / 2).reduced(3, 0)); wave[1].setBounds(r.reduced(3, 0)); }
    int cols = advanced ? 4 : 2, cw = a.getWidth() / cols, ch = a.getHeight() / (advanced ? 4 : 2), n = 0;
    for (int i = 2; i < 19; ++i) { bool vis = advanced ? i < 15 : i >= 15; knob[i].setVisible(vis); name[i].setVisible(vis); if (!vis) continue;
      int slot = advanced ? n : (i == 18 ? 0 : i - 14); ++n;
      Rectangle<int> c(a.getX() + slot % cols * cw, a.getY() + slot / cols * ch, cw, ch);
      name[i].setBounds(c.removeFromBottom(18)); knob[i].setBounds(c.reduced(2)); }
  }
};
AudioProcessorEditor* Synth::createEditor() { return new Editor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Synth(); }
