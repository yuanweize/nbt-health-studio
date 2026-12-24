<!-- SPDX-License-Identifier: MPL-2.0 -->
# Privacy

- **Stored**: only in the app's private folder on the head unit (`NBT_DATA_DIR`): history rows (UTC time and values), trips, the odometer at the last oil service you marked, the last report. Removing the app removes them.
- **Never collected**: VIN (`vehicle.VIN` and `22 F190` are never requested; tests check), position, phone contacts, accounts.
- **Never sent**: the app has no network capability. The phone page goes through NBT Manager's companion bridge to your paired phone only. A fault-code "Search the web" button is opened by your phone's browser with the code and unit name only.
- **QR report**: plain text you choose to scan; it contains the summary on screen, nothing identifying.
- **Logs**: NBT Manager's log may contain the app's diagnostic lines (identifiers, counts), never values that identify the car.
