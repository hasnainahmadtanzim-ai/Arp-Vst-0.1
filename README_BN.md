# Arp Test প্লাগইন: ব্যবহার করার নিয়ম

## ১. GitHub এ আপলোড
1. github.com এ ফ্রি অ্যাকাউন্ট খোলো, তারপর **New repository** বানাও (নাম: ArpTest, Public বা Private যেকোনোটা)।
2. এই ZIP ফাইলটা আগে **Extract** করো।
3. রিপোজিটরিতে **Add file > Upload files** এ ক্লিক করো, তারপর এক্সট্র্যাক্ট করা ফোল্ডারের ভেতরের **সব ফাইল ও ফোল্ডার** (CMakeLists.txt, Source, installer, .github) টেনে এনে ছাড়ো। `.github` ফোল্ডারটা অবশ্যই থাকতে হবে।
4. **Commit changes** চাপো।

## ২. বিল্ড ও ডাউনলোড
1. রিপোজিটরির **Actions** ট্যাবে যাও, "Build Windows VST3 + Installer" চলছে দেখবে (৫-১৫ মিনিট লাগতে পারে)।
2. সবুজ টিক এলে ওই রানে ক্লিক করো, নিচে **Artifacts** এ `ArpTest-Installer` ডাউনলোড করো।
3. ZIP খুলে `ArpTest-Setup.exe` চালাও (Windows "Unknown publisher" বললে More info > Run anyway)।
4. ইনস্টলার দুটো প্লাগইন বসাবে: **Arp Test FX** আর **Arp Test Inst**।

লাল ক্রস এলে ওই রানের এরর লগটা কপি করে আমাকে দাও।

## ৩. Studio One এ টেস্ট
Studio One চালু করে Options > Locations > VST Plug-ins এ গিয়ে **Reset Blocklist** আর **Rescan** করো।

**টেস্ট A (Insert):** Omnisphere ইনস্ট্রুমেন্ট ট্র্যাকের Insert স্লটে "+" চেপে **Arp Test FX** যোগ করো। একটা কর্ড (যেমন C-E-G) ধরে রাখো। কর্ড ভেঙে একটা একটা করে নোট বাজলে সফল।

**টেস্ট B (আলাদা ট্র্যাক):** নতুন Instrument Track এ **Arp Test Inst** লোড করো, তারপর Omnisphere ট্র্যাকের MIDI ইনপুট হিসেবে ওই ট্র্যাক বা তার আউটপুট বেছে নাও। কর্ড বাজিয়ে দেখো।

কোনটায় কী হলো (বাজলো / বাজলো না / কর্ড যেমন ছিল তেমনই বাজলো) আমাকে জানাও।
