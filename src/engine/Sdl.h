#pragma once

class Sdl {
public:
	Sdl();
	~Sdl();
	Sdl(const Sdl&) = delete;
	Sdl& operator=(const Sdl&) = delete;
	bool ok() const;
private:
	bool m_ok = false;
};