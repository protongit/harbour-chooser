Name:       harbour-chooser
Summary:    Multi-touch random chooser
Version:    1.0.0
Release:    1
License:    GPL-3.0-or-later
URL:        https://github.com/UrAvgCode/Chooser
Source0:    %{name}-%{version}.tar.bz2
Requires:   sailfishsilica-qt5 >= 0.10.9
BuildRequires:  pkgconfig(sailfishapp) >= 1.0.2
BuildRequires:  pkgconfig(Qt5Core)
BuildRequires:  pkgconfig(Qt5Qml)
BuildRequires:  pkgconfig(Qt5Quick)
BuildRequires:  pkgconfig(Qt5Multimedia)
BuildRequires:  pkgconfig(Qt5Feedback)
BuildRequires:  desktop-file-utils

%description
Chooser is a multi-touch decision maker: everybody puts a finger on the
screen and the app picks a random finger, splits the group into balanced
teams, or numbers every finger in a random order. This is a native Sailfish
OS port of the Android app Chooser by UrAvgCode.

%prep
%setup -q -n %{name}-%{version}

%build
%qmake5
%make_build

%install
%qmake5_install

desktop-file-install --delete-original       \
  --dir %{buildroot}%{_datadir}/applications             \
   %{buildroot}%{_datadir}/applications/*.desktop

%files
%defattr(-,root,root,-)
%{_bindir}/%{name}
%{_datadir}/%{name}
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/*/apps/%{name}.png
