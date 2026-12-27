# Headers for the Harmattan telephony UI reconstructions

PHASE 1 READY: `make check` passes. Every header compiles alone with the Madde gcc 4.4.1, the
object sizes hold, and every symbol that call-ui, call-history, libdialerui0, libcallui0 and
libstatusindicatormenu-call import from these six libraries is declared with the same
mangled name.

Add one `-I<this repo>/include/<dir>` per directory you need. The headers also need
`-I$(QTINC)/QtMobility -I$(QTINC)/QtContacts -I$(INC)/meegotouch` (see the Makefile).

| directory | library | source of the header |
|---|---|---|
| dialerui | libdialerui0.so.0.0.12 | dynsym, moc data, RTTI, `operator new` sizes in the consumers. Authoritative, kept in step with libdialerui-match |
| callui | libcallui0.so.2.2011.08 | same. Authoritative, kept in step with libcallui-match |
| contactswidgets | libcontactswidgets.so.0.12.42 | dynsym, moc data, vtables, constructors. Only the classes the consumers use |
| contactsvoicemail | libcontactsvoicemail.so.0.12.42 | same |
| messagingif | libmessagingif0.so.0.0.27 | same. The proxy, sendSMS and the VCard functions are left out |
| commhistory | libcommhistory.so.0.0.1 | upstream, unmodified: github.com/sailfishos/libcommhistory, tag `harmattan/1.3.12.5`, src/*.h (LGPL 2.1) |
| emergencycaller | libemergencycaller.so.0.57.0 | dynsym, moc data, RTTI, vtables, `operator new` sizes. Authoritative, kept in step with libemergencycaller-match |

libcontactsutils is needed at link time only (no consumer imports from it).

## Facts from the binaries

- Class sizes (test/symbols.cpp checks them): DialerWidget, DTMFDialog, AvatarWidget and
  VoicemailDialog 0x20; MultiContactsSheet 0x40 (call-history's subclass is 0x48, its own
  members start at 0x40); Tones, CallUiServiceApi, PendingCallRequest, Voicemail and
  MessagingIf 0x0c; VoicemailNumber 8 (polymorphic).
- `ContactsGui::openContactCard/editContact/openContactMergePicker` return a
  `QSharedPointer<ContactsGuiActionResult>` (hidden first argument, 8 bytes, strong count at
  +8). `contactPicker` returns a plain pointer.
- `VoicemailStore::voicemailContactGUID` is a `QLatin1String` (4 bytes, passed to
  `QVariant(const QLatin1String &)`).
- `~MessagingIf()` and `~DialerAccountSelector()` are implicit: consumers inline them.
- New virtual functions: DialerAccountSelector slots 12 and 13, MessagingIf slot 15
  (setService), Voicemail 12 and 13, VoicemailDialog 72 (onStoreVoicemailNumbersComplete).

## Guesses

- Header file names (except commhistory) and `d`/`m_` member names.
- Slot 12 of DialerAccountSelector, `isCellular() const`. The library never calls it. The
  call-history override compares its account path (+0x0c) with the ring account.
- Enumerator names of DialButton, DialerWidget::Mode, Tones::Volume,
  ContactsPickerFilter::FilterFlag, ContactsPickerSort::SortOrder, VoicemailNumber::Type
  and Voicemail::VoicemailError. The type names are real. Whether ContactsPickerFilter and
  ContactsPickerSort are classes or namespaces is unknown (same mangling).
- Default arguments that moc does not show: `contactPicker`, `showSmsEditor`,
  `MessagingIf(preferredService)`, and the constructors' `parent`.
- `explicit`, and constness of functions that are not exported as const.
- MultiContactsSheet's member types, the name of the VoicemailDialog constructor argument.

## License

Our work here is
under the GNU LGPL 2.1, like the open MeeGo Touch projects. See `LICENSE.LGPL`.
Files with their own license notice keep it. This gives no rights to
Nokia's original closed programs.
